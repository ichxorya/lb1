#!/usr/bin/env python3
"""Link src/ into a private copy of the game, so the exe runs our code.

    tools/hybrid.py [--crash] [--no-stubs] [--skip ADDR[,ADDR...]]

Writes play/game/LB1.exe and build/hybrid.map (new address, original address,
size, kind, name); orig/ is only read. All of src/ is compiled and appended to
the original as a section .lb1, then:

  matched  // FUNCTION: code, relocated with the original's own operands. The
           original body becomes a jmp to it and int3. One under 5 bytes (no
           room) or holding a catch block is left as it was
  stub     // STUB: code whose symbols all resolve: a jmp to it. Not a static
           one: VC8 picks a static function's registers itself, so only matched
           bytes agree with the original's callers. Nor one under half the
           original's size: that body is a placeholder. Any other that breaks
           the game goes in tools/hybrid-skip.txt
  missing  everything else runs the original's code. --crash: a message box at
           the first one the previous run's log does not name

The first call of every stub and missing function is logged to
play/game/lb1.log.

tools/hybrid_rt.c is the part that runs inside the exe. `make hybrid` builds
and starts it. This is for looking at; only matching bytes count.
"""
import argparse, bisect, csv, os, re, struct, sys
from collections import Counter, defaultdict
from functools import partial
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402
import pefile  # noqa: E402

PLAY = Path(os.environ.get("PLAY", match.ROOT / "play"))
OUT = PLAY / "game/LB1.exe"
LOG = PLAY / "game/lb1.log"
MAP = match.BUILD / "hybrid.map"
SYMBOLS = match.ROOT / "tools/symbols"
SKIP = match.ROOT / "tools/hybrid-skip.txt"
RUNTIME = match.ROOT / "tools/hybrid_rt.c"
EXEC, WRITE = 0x20000000, 0x80000000  # section flags
RELOCS = (coff.DIR32, coff.REL32)
# a symbol whose name says where the original has it
NAMED = re.compile(r"(?:FUN_|DAT_|[Uu]nk_?)(?:0x)?([0-9a-f]{8})(?![0-9a-f])|\bg_([0-9a-f]{6})\b")


def listed(path):
    """The fields of each line of an address list; # lines are comments."""
    for line in open(path):
        if line.strip() and not line.startswith("#"):
            yield line.split()


def addend(content, r):
    return struct.unpack_from("<i", content, r.address)[0]


class Blob:
    """The section being built, at va."""

    def __init__(self, va):
        self.va, self.data = va, bytearray()

    def add(self, content, align=16):
        self.data += b"\xcc" * (-len(self.data) % align)
        at = self.va + len(self.data)
        self.data += content
        return at

    def put(self, site, value):
        struct.pack_into("<I", self.data, site - self.va, value & 0xffffffff)


def link(blob, secs, roots, external):
    """Place the sections `roots` of one object and all they pull in.
    external(symbol, relocation type) is the address of a symbol outside them,
    True to pull in the section that defines it, or None.
    ({section number: address}, None), or (None, the symbol that does not
    resolve) with nothing placed."""
    need, queue, fixes = dict.fromkeys(roots), list(roots), []
    for i in queue:  # grows while we walk it
        for r in secs[i - 1].relocations:
            sym, at = r.symbol, None
            if r.type not in RELOCS:
                return None, sym
            if sym.section_idx not in need:
                at = external(sym, r.type)
                if at is None:
                    return None, sym
                if at is True:
                    need[sym.section_idx], at = None, None
                    queue.append(sym.section_idx)
            fixes.append((i, r, at))
    placed = {}
    for i in need:
        align = (secs[i - 1].flags >> 20) & 0xF
        placed[i] = blob.add(secs[i - 1].content, max(16, 1 << align >> 1))
    for i, r, at in fixes:
        site = placed[i] + r.address
        if at is None:
            at = placed[r.symbol.section_idx] + r.symbol.value
        at += addend(secs[i - 1].content, r)
        blob.put(site, at - (site + 4) if r.type == coff.REL32 else at)
    return placed, None


class Resolver:
    """Where in the original a stub's symbol is. matched: {address: (tu, name,
    function symbol)}."""

    def __init__(self, tus, exe, matched):
        self.base, self.exe, self.matched = exe.base, exe, matched
        self.checker = reloccheck.Checker(tus, exe)
        # what the matched functions use each symbol for: per TU, and overall
        self.uses, self.everywhere = defaultdict(lambda: defaultdict(Counter)), defaultdict(Counter)
        for addr, (tu, _, fs) in matched.items():
            sec = tu.secs[fs.section_idx - 1]
            for r in sec.relocations:
                if r.address < fs.value or r.type not in RELOCS or r.symbol.section_idx == fs.section_idx:
                    continue
                target = exe.operand(addr, len(sec.content) - fs.value, r.address - fs.value, r.type == coff.REL32)
                at = exe.thunk(target) - addend(sec.content, r)
                self.uses[tu][r.symbol.name][at] += 1
                self.everywhere[r.symbol.name][at] += 1
        exe.pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
        self.imports = {i.name.decode(): i.address
                        for d in exe.pe.DIRECTORY_ENTRY_IMPORT for i in d.imports if i.name}
        # the original compares function pointers by their incremental-link thunk
        self.thunks = {exe.thunk(va): va for va in range(reloccheck.ILT_LO, reloccheck.ILT_HI, 5)
                       if exe.thunk(va) != va}
        names = {int(r["pc_addr"], 16): r["demangled"].split("(")[0].lstrip("_")
                 for r in csv.DictReader(open(SYMBOLS / "pc-names.csv"))}
        names |= {int(a, 16): n for a, n, *_ in listed(SYMBOLS / "confirmed.txt")}
        self.known = defaultdict(set)
        for a, n in names.items():
            self.known[n].add(a)

    def imported(self, name):
        """The import table slot an __imp_ symbol names, or None."""
        if not name.startswith("__imp_"):
            return None
        rest = name.removeprefix("__imp_")
        key = rest[1:].split("@@")[0] if rest.startswith("?") else rest
        return self.imports.get(key) or self.imports.get(re.sub(r"@\d+$", "", key).removeprefix("_"))

    def external(self, tu, sym, kind):
        """For link(): a stub's symbol, outside the sections already pulled in."""
        readonly = sym.section_idx > 0 and not tu.secs[sym.section_idx - 1].flags & WRITE
        if readonly and sym.name.startswith(("__real@", "??_C@", "$SG")):
            return True
        at = self.address(tu, sym, readonly)
        if at is not None:
            # a static function takes its arguments where our copy wants them
            if (sym.type == 32 and sym.section_idx > 0 and sym.storage_class == coff.STATIC
                    and self.exe.thunk(at) not in self.matched):
                return None
            return self.thunks.get(at, at) if kind == coff.DIR32 else at
        # ours to place if constant; a variable of our own would split the game's state
        return True if readonly else None

    def address(self, tu, sym, readonly):
        name = sym.name
        at = self.checker.resolve(tu, sym)
        if not isinstance(at, str):
            return at
        if used := self.uses[tu].get(name):
            return used.most_common(1)[0][0]
        if same := self.checker.mangled.get(name):  # copies of one source function
            return min(same)
        static = sym.section_idx > 0 and sym.storage_class == coff.STATIC
        if not static and (used := self.everywhere.get(name)):
            return used.most_common(1)[0][0]
        d = tu.dem.get(name, name)
        m = None if "`" in d else reloccheck.CALLCONV.search(match.untemplate(d))
        qualified = m.group(1) if m else reloccheck.data_key(d, name)
        if not readonly and (hit := NAMED.search(qualified.rsplit("::", 1)[-1])):
            return int(hit.group(1) or hit.group(2), 16)
        if name == "___ImageBase":
            return self.base
        if (at := self.imported(name)) is not None:
            return at
        if sym.type == 32 and sym.section_idx == 0:
            found = self.known.get(qualified.lstrip("_"), ())
            if len(found) == 1:
                return next(iter(found))
        return None


def jmp(at, to):
    return b"\xe9" + struct.pack("<I", (to - at - 5) & 0xffffffff)


def write_exe(exe, data, blob, entry):
    """data (the original, patched) plus blob as section .lb1, entered at entry."""
    pe = exe.pe
    opt, head = pe.OPTIONAL_HEADER, pe.FILE_HEADER
    slot = (head.get_file_offset() + head.sizeof() + head.SizeOfOptionalHeader + 40 * head.NumberOfSections)
    if slot + 40 > opt.SizeOfHeaders or any(data[slot:slot + 40]):
        match.die("no room in the exe's header for another section")
    up = lambda n, a: (n + a - 1) // a * a
    rva = blob.va - exe.base
    data += bytes(up(len(data), 0x1000) - len(data))
    raw = up(len(blob.data), 0x1000)
    struct.pack_into("<8sIIIIIIHHI", data, slot, b".lb1", len(blob.data), rva, raw, len(data), 0, 0, 0, 0, 0xE0000060)
    data += blob.data + bytes(raw - len(blob.data))
    text = pe.get_section_by_rva(opt.AddressOfEntryPoint)  # lb1_first_call writes to it
    struct.pack_into("<I", data, text.get_field_absolute_offset("Characteristics"), text.Characteristics | WRITE)
    struct.pack_into("<H", data, head.get_field_absolute_offset("NumberOfSections"), head.NumberOfSections + 1)
    for field, value in (("SizeOfImage", up(rva + len(blob.data), opt.SectionAlignment)),
                         ("CheckSum", 0), ("AddressOfEntryPoint", entry - exe.base)):
        struct.pack_into("<I", data, opt.get_field_absolute_offset(field), value)
    OUT.parent.mkdir(parents=True, exist_ok=True)
    part = OUT.with_name(f"{OUT.name}.{os.getpid()}")
    part.write_bytes(data)
    os.replace(part, OUT)  # a game still running keeps the file it mapped


def main(argv):
    ap = argparse.ArgumentParser(description="Link src/ into play/game/LB1.exe (see the top of this file).")
    ap.add_argument("--crash", action="store_true", help="stop at the first undecompiled function not in lb1.log")
    ap.add_argument("--no-stubs", action="store_true", help="run the original instead of every STUB")
    ap.add_argument("--skip", default="", help="STUB addresses to leave to the original, comma separated")
    opts = ap.parse_args(argv)
    skip = {int(a, 16) for a in opts.skip.split(",") if a}
    skip |= {int(f[0], 16) for f in listed(SKIP)}

    srcs = reloccheck.sources()
    match.compile_all(srcs)
    tus = [reloccheck.TU(src, match.compile_tu(src)) for src in srcs]
    match.demangle(sorted({s.name for tu in tus for s in tu.obj.symbols}))  # one llvm-undname for all

    exe = reloccheck.Exe()
    sizes = match.orig_sizes()
    zero = sorted(int(a, 16) for a, n, *_ in listed(SYMBOLS / "sizes.tsv") if n == "0")  # no function there
    nowhere = set(zero)

    matched, stubs = {}, {}
    for tu in tus:
        for addr, name in tu.ann:
            if addr not in nowhere and addr not in matched:
                try:
                    matched[addr] = tu, name, tu.symbol(addr, name)
                except LookupError:
                    pass
        for addr, name in match.annotations(tu.src, stubs=True):
            if addr not in nowhere:
                stubs.setdefault(addr, (tu, name))

    names = {int(a, 16): n for a, n, *_ in listed(SYMBOLS / "confirmed.txt")} | match.load_names()
    scores = {int(f[0], 16): f[1] for f in listed(SYMBOLS / "fuzzy.tsv")}
    blob = Blob(exe.base + exe.pe.OPTIONAL_HEADER.SizeOfImage)
    jumps = {}     # original address -> (where to, bytes of the body to erase)
    watched = []   # (address, log line, its entry once called, stop there instead)
    ranges = []    # (lo, hi, text): what a crash is named after
    rows = []      # of hybrid.map
    strings = {}

    def label(addr, note=""):
        return f"0x{addr:08x} {names.get(addr, f'FUN_{addr:08x}')}{note}"

    def cstr(text):
        if text not in strings:
            strings[text] = blob.add(text.encode("latin-1", "replace") + b"\0", 1)
        return strings[text]

    in_place = 0
    for addr, (tu, name, fs) in sorted(matched.items()):
        sec = tu.secs[fs.section_idx - 1]
        code = sec.content[fs.value:]
        n = len(code)
        relocs = [(r.address - fs.value, r) for r in sec.relocations if r.address >= fs.value]
        offs = [off for off, _ in relocs]
        if match.mask(code, offs) != match.mask(exe.read(addr, n), offs):
            match.die(f"{addr:08x} {name} no longer matches, run make match [{tu.src.relative_to(match.ROOT)}]")
        k = bisect.bisect_right(zero, addr)
        if n < 5 or (k < len(zero) and zero[k] < addr + n):  # no room for a jmp; a catch block
            in_place += 1
            ranges.append((addr, addr + n, label(addr)))
            rows.append((addr, addr, n, "in-place", name))
            continue
        at = blob.add(code)
        for off, r in relocs:
            if r.type not in RELOCS:
                match.die(f"{addr:08x} {name}: relocation type {r.type:#x}")
            rel = r.type == coff.REL32
            # jump tables and labels move with the function; everything else is
            # where the original's own operand says
            if r.symbol.section_idx == fs.section_idx and r.symbol.name != fs.name:
                target = at - fs.value + r.symbol.value + addend(sec.content, r)
            else:
                target = exe.operand(addr, n, off, rel)
            blob.put(at + off, target - (at + off + 4) if rel else target)
        jumps[addr] = at, n
        ranges.append((at, at + n, label(addr)))
        rows.append((at, addr, n, "matched", name))
    moved = len(jumps)

    resolver = Resolver(tus, exe, matched)
    linked = set()
    for addr, (tu, name) in sorted(stubs.items()):
        if opts.no_stubs or addr in skip or addr in matched or sizes.get(addr, 0) < 5:
            continue
        try:
            fs = tu.symbol(addr, name)
        except LookupError:  # not compiled
            continue
        ours = len(tu.secs[fs.section_idx - 1].content) - fs.value
        if fs.storage_class == coff.STATIC or ours * 2 < sizes.get(addr, 0):
            continue
        placed, bad = link(blob, tu.secs, [fs.section_idx], partial(resolver.external, tu))
        if bad:
            print(f"hybrid: {addr:08x} {name}: stub does not link: {tu.dem.get(bad.name, bad.name)}")
            continue
        linked.add(addr)
        text = label(addr, f" (stub, {scores[addr]}%)" if addr in scores else " (stub)")
        watched.append((addr, text, jmp(addr, placed[fs.section_idx] + fs.value), False))
        for i, at in placed.items():
            if tu.secs[i - 1].flags & EXEC:
                ranges.append((at, at + len(tu.secs[i - 1].content), text))
        rows.append((placed[fs.section_idx] + fs.value, addr,
                     len(tu.secs[fs.section_idx - 1].content) - fs.value, "stub", name))

    # --- the runtime ----------------------------------------------------------
    obj = match.BUILD / "hybrid_rt.obj"
    r = match.cl(RUNTIME, "/GS-", f"/FoZ:{obj}")
    if r.returncode:
        match.die(f"compile failed for {RUNTIME}:\n{r.stdout}{r.stderr}")
    rt = coff.parse(obj)
    log_path = cstr("Z:" + str(LOG.resolve()).replace("/", "\\"))
    placed, bad = link(blob, rt.sections,
                       [i + 1 for i, s in enumerate(rt.sections) if not s.name.startswith((".debug", ".drectve"))],
                       lambda sym, kind: log_path if sym.name == "_lb1_log_path" else resolver.imported(sym.name))
    if bad:
        match.die(f"{RUNTIME.name}: unresolved {bad.name}")
    runtime = {s.name: placed[s.section_idx] + s.value for s in rt.symbols if s.section_idx in placed}

    logged = set()
    if not opts.crash:
        LOG.unlink(missing_ok=True)
    elif LOG.exists():
        logged = {int(line.split()[0], 16) for line in LOG.read_text(errors="replace").splitlines()
                  if line.startswith("0x")}
    else:
        print("hybrid: no lb1.log: run make hybrid first, or this stops before the intro")

    missing = [a for a in sorted(sizes) if a not in matched and a not in linked and a not in nowhere
               and a % 16 == 0 and sizes[a] >= 5]
    for addr in missing:
        text = label(addr, " (not decompiled)" if addr not in stubs else " (stub, not linked)")
        ranges.append((addr, addr + sizes[addr], text))
        rows.append((addr, addr, sizes[addr], "missing", names.get(addr, f"FUN_{addr:08x}")))
        if addr not in logged:
            watched.append((addr, text, exe.read(addr, 5), opts.crash))
    for addr, text, head, crash in watched:
        record = blob.add(struct.pack("<III8s", addr, cstr(text), crash, head), 4)
        # pushfd; pushad; push record; call lb1_first_call; add esp,4; popad; popfd; jmp addr
        at = blob.add(b"\x9c\x60\x68" + struct.pack("<I", record) + b"\xe8\0\0\0\0\x83\xc4\x04\x61\x9d\xe9\0\0\0\0")
        blob.put(at + 8, runtime["_lb1_first_call"] - (at + 12))
        blob.put(at + 18, addr - (at + 22))
        jumps[addr] = at, 5

    ranges.sort()
    table = blob.add(b"".join(struct.pack("<III", lo, hi, cstr(text)) for lo, hi, text in ranges), 4)
    # push count; push ranges; call lb1_init; add esp,8; jmp the exe's entry point
    entry = blob.add(b"\x68" + struct.pack("<I", len(ranges)) + b"\x68" + struct.pack("<I", table)
                     + b"\xe8\0\0\0\0\x83\xc4\x08\xe9\0\0\0\0")
    blob.put(entry + 11, runtime["_lb1_init"] - (entry + 15))
    blob.put(entry + 19, exe.base + exe.pe.OPTIONAL_HEADER.AddressOfEntryPoint - (entry + 23))

    data = bytearray(match.EXE.read_bytes())
    for addr, (to, erase) in jumps.items():
        off = exe.pe.get_offset_from_rva(addr - exe.base)
        data[off:off + erase] = jmp(addr, to) + b"\xcc" * (erase - 5)
    write_exe(exe, data, blob, entry)
    MAP.write_text("".join(f"{new:08x} {old:08x} {n:6d} {kind:8s} {name}\n" for new, old, n, kind, name in sorted(rows)))
    print(f"hybrid: {moved} matched functions moved, {in_place} matched in place, {len(linked)} stubs linked, "
          f"{len(stubs.keys() - matched.keys() - linked)} fall back, {len(missing)} not decompiled -> "
          f"{os.path.relpath(OUT)}")


if __name__ == "__main__":
    main(sys.argv[1:])
