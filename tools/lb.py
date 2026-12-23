#!/usr/bin/env python3
"""One call per step of matching a function; works from any directory, in or out of `nix develop`.

    tools/lb.py row 0xADDR [0x...]     all there is to know before writing: brief, note, twin, disassembly
    tools/lb.py puzzle 0xADDR [0x...]  the same for a stub that is almost there: our body, its spots, lookalikes
    tools/lb.py page 0xADDR N [puzzle] page N of a `row` (or `puzzle`) that did not fit in one output
    tools/lb.py why 0xADDR [0x...]     score, structural distance, idiom tags, differing spots with the source lines
    tools/lb.py more 0xADDR            the spots `why` had no room for
    tools/lb.py asm 0xADDR FROM [TO]   the original's instructions from offset to offset, as `why` numbers them
    tools/lb.py def [FILE] NAME...     the types, functions, globals and macros of those names, whole
    tools/lb.py end FILE...            manifest line, bad relocations, clang-format

`row` shows saga-pc's most similar function once tools/twinmap.py has run, and
our own once tools/siblings.py has. How to work with it: docs/agents.md.
"""
import contextlib
import csv
import functools
import hashlib
import importlib.util
import io
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MAIN = Path(subprocess.run(["git", "rev-parse", "--path-format=absolute", "--git-common-dir"], cwd=ROOT,
                           capture_output=True, text=True).stdout.strip() or ROOT / ".git").parent
SAGA_PC = next((p for p in (Path(os.environ.get("SAGA_PC", ROOT / "ref/saga-pc")), MAIN / "ref/saga-pc") if (p / "src").exists()),
               ROOT / "ref/saga-pc")
MARK = re.compile(r"^// (FUNCTION|STUB|SYNTHETIC): LEGOBATMAN 0x([0-9a-fA-F]+)")


def env():
    """A worktree has no toolchain and no exe of its own: use the main checkout's."""
    out = dict(os.environ, NO_COLOR="1", SAGA_PC=str(SAGA_PC))
    chain = MAIN / "toolchain"
    for name, own, there in (("EXE", "orig/LEGOBatman.exe", MAIN / "orig/LEGOBatman.exe"), ("LB1_TOOLCHAIN", "toolchain", chain),
                             ("VC8", "toolchain/vc8", chain / "vc8"), ("WINSDK6", "toolchain/winsdk6", chain / "winsdk6"),
                             ("DXSDK", "toolchain/dxsdk", chain / "dxsdk")):
        if not Path(out.get(name) or ROOT / own).exists() and there.exists():
            out[name] = str(there)
    return out


ENV = env()


def run(*cmd, keep=8000):
    r = subprocess.run([str(c) for c in cmd], cwd=ROOT, env=ENV, capture_output=True, text=True)
    out = (r.stdout + (r.stderr if r.returncode else "")).rstrip()
    return out if len(out) <= keep else out[:keep] + f"\n[cut: {len(out) - keep} more characters]"


def tool(name, *args, **kw):
    return run(sys.executable, f"tools/{name}.py", *args, **kw)


FACTS, CODE = {}, {}


def load(addrs):
    """What brief.py says about each and its disassembly: one process for all, starting one costs a second."""
    hexes = [f"{a:#x}" for a in addrs]
    for m in re.finditer(r"^([0-9a-f]{8})  .*(?:\n(?![0-9a-f]{8}  ).*)*", tool("brief", *hexes, keep=10**6), re.M):
        FACTS[int(m[1], 16)] = m[0].rstrip()
    for m in re.finditer(r"^=== ([0-9a-f]{8}).*(?:\n(?!=== ).*)*", tool("short", *hexes, keep=10**6), re.M):
        CODE[int(m[1], 16)] = m[0]


def facts(addr):
    """What tools/brief.py says about addr."""
    if addr not in FACTS:
        FACTS[addr] = tool("brief", f"{addr:#x}")
    return FACTS[addr]


@functools.cache
def tsv_row(addr):
    """addr's file and size, and its twin in saga-pc if tools/twinmap.py found one."""
    out, path = {}, ROOT / "build/sagapc-map.tsv"
    if path.exists():
        with path.open() as f:
            for r in csv.DictReader(f, delimiter="\t"):
                if int(r["addr"], 16) == addr:
                    out = {"size": r["size"], "ratio": r["ratio"], "saga_pc_twin": f"{r['pc_func']}:{r['pc_obj']}"}
    mark = re.compile(rf"^// (?:FUNCTION|STUB|SYNTHETIC): LEGOBATMAN 0x0*{addr:x}\b", re.M | re.I)
    here = next((f for e in ("*.cpp", "*.c") for f in (ROOT / "src").rglob(e) if mark.search(f.read_text(errors="replace"))), None)
    if here:
        out["file"] = str(here.relative_to(ROOT))
    elif m := re.search(r"^  file: (src/\S+)", facts(addr), re.M):
        out["file"] = m[1]
    if "size" not in out and (m := re.search(r"  (\d+) B  \[", facts(addr))):
        out["size"] = m[1]
    return out


class Rounds:
    """What was tried on a function: the file as last looked at, and every score since.
    Functions that never closed once took half of all tokens, three times the
    turns of those that did, so a stall is called here and not left to judgment.
    Three flat rounds: 5 of 116 matches lost, 92 of 493 wasted rounds saved, and a
    round costs a tenth of a match. Two flat rounds only break even.
    A long function's score can fall while it gets better (0x005bf600): twice the patience."""

    def __init__(self, addr):
        self.path = ROOT / f"build/rounds/{addr:08x}.json"
        row = tsv_row(addr)
        self.src = ROOT / row.get("file", "-")
        self.STALL, self.MOST = (6, 30) if int(row.get("size", 0)) >= 1500 else (3, 10)
        self.known = json.loads(self.path.read_text()) if self.path.exists() else {"file": "", "scores": []}

    def digest(self):
        return hashlib.sha1(self.src.read_bytes()).hexdigest() if self.src.is_file() else ""

    def settle(self):
        """An edit sent in the same response may still be landing: wait for it."""
        end = time.time() + 8
        while self.digest() == self.known["file"] and time.time() < end:
            time.sleep(0.2)
        if self.digest() == self.known["file"]:
            return False
        seen = None
        while seen != (seen := self.digest()):
            time.sleep(0.4)
        return True

    def save(self):
        self.known["file"] = self.digest()
        self.path.parent.mkdir(parents=True, exist_ok=True)
        self.path.write_text(json.dumps(self.known))

    def verdict(self, pct, distance):
        """The rounds so far, this one against the best of them, and whether to go on.
        A round is better when its structural distance is lower, or the same and its score higher."""
        s, d = self.known["scores"], self.known.setdefault("distances", [])
        if pct < 100:
            s.append(pct)
            d.append(distance)
        keys = [(-x, p) for x, p in zip(d, s[-len(d):])]
        line = (f"round {len(s)}, scores {' '.join(f'{x:g}' for x in s[-8:])}, "
                f"distances {' '.join(map(str, d[-8:]))}")
        if len(keys) > 1 and keys[-1] != (best := max(keys[:-1])):
            line += ("\nbetter than your best: keep it" if keys[-1] > best else
                     f"\nworse than your best (distance {-best[0]}, score {best[1]:g}): put that one back")
        stalled = len(keys) > self.STALL and max(keys[-self.STALL:]) <= max(keys[:-self.STALL])
        if pct < 100 and self.known.get("capped", True) and (stalled or len(s) >= self.MOST):
            return line + "\nSTOP: this one is over. Restore the best version, leave it `// STUB:` with its note, take the next."
        return line


def twin(r):
    """The twin's body, by the name before its parameter list."""
    decl, _, src = r.get("saga_pc_twin", "").rpartition(":")
    if not decl:
        return "none" if (ROOT / "build/sagapc-map.tsv").exists() else "not known: run tools/twinmap.py once"
    while (flat := re.sub(r"<[^<>]*>", "", decl)) != decl:  # template arguments
        decl = flat
    m = re.search(r"([\w:~]+)\s*(?:\(|$)", re.sub(r"\)\s*const$", ")", decl))
    if m and re.match(r"(std|stdext)::", m[1]):
        return (f"{r['saga_pc_twin']}, ratio {r['ratio']}: VC8's own STL. Do not write the body: one explicit "
                'instantiation matches ("VC8\'s own STL" in brain/vc8/inlining-and-tu.md)')
    if not m:
        return f"{decl} in ref/saga-pc/{src}, ratio {r['ratio']}: an operator"
    name = m[1]
    head = f"{name} in ref/saga-pc/{src}, ratio {r['ratio']}"
    if float(r["ratio"]) < 0.7:
        return head + " (too far off to print)"
    path, (owner, _, last) = SAGA_PC / src, name.rpartition("::")
    lines = path.read_text(errors="replace").splitlines()
    for short in dict.fromkeys((name, name.lstrip("_"), last)):  # C's underscore, a body inside its class
        if found := list(definitions(lines, short)):
            break
    else:  # an inline member: the header with its class
        for path in sorted((SAGA_PC / "src").rglob("*.h")) if owner else ():
            text = path.read_text(errors="replace")
            if at := re.search(rf"^.*\b(?:class|struct) {re.escape(owner.rpartition('::')[2])}\b[^;]*$", text, re.M):
                lines = text.splitlines()
                lines[:text[:at.start()].count("\n")] = [""] * text[:at.start()].count("\n")
                if found := list(definitions(lines, short)):
                    head = f"{name} in ref/saga-pc/{path.relative_to(SAGA_PC)}, ratio {r['ratio']}"
                    break
        else:
            return head + ": body not found, grep the file"
    want = decl[decl.index("("):].count(",") if "(" in decl else None  # an overload: by its number of parameters
    i, end = next(((i, k) for i, k in found if want is not None and "\n".join(lines[i:k + 1]).split("{")[0].count(",") == want), found[0])
    body = "\n".join(lines[i:end + 1])
    ours = ROOT / r.get("file", "")
    ours = ours.read_text(errors="replace") if ours.is_file() else ""
    if here := next(definitions(ours.splitlines(), short), None):
        head += f". OUR FILE ALREADY DEFINES {short}, line {here[0] + 1}: use it or rename it"
    return f"{head}, line {i + 1}\n" + body + around(lines, short, body, ours) + volatiles(path, body)


def definitions(lines, name):
    """(first, last) line of every function called name that has a body."""
    for i, line in enumerate(lines):
        if name not in line:
            continue
        m = re.match(r"(\s*)(?!(?:if|else|while|for|switch|return)\b)(?:[A-Za-z_].*)?(?<!\w)" + re.escape(name) + r"\s*\(", line)
        if not m:
            continue
        for j in range(i, min(i + 12, len(lines))):  # a prototype ends in ';' before any '{'
            if "{" in lines[j] or lines[j].rstrip().endswith(";"):
                break
        if "{" not in lines[j]:
            continue
        yield i, next((k for k in range(j, len(lines)) if lines[k].startswith(m[1] + "}") or (k == j and "}" in lines[k])), j)


def around(lines, own, body, ours):
    """What VC8 sees around the twin and the body does not show: functions, macros and
    globals of its file that it uses. Many near-misses hang on one of these."""
    names = dict.fromkeys(re.findall(r"[A-Za-z_]\w+", re.sub(r'//.*|"[^"\n]*"', "", body)))
    calls = set(re.findall(r"(\w+)\s*\(", body))
    state = lambda n: ("we define it too" if any(True for _ in definitions(our_lines, n)) else
                       "ours only mentions it" if re.search(rf"\b{n}\b", ours) else "not in our file by this name")
    our_lines, out, room = ours.splitlines(), [], 4000
    own_names = set(re.findall(r"(?<!return)(?<!else)[\w>][\s*&]+(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=[^=]|[;,)(])", body)) - calls  # its locals and parameters
    for n in names:
        if n == own or n in own_names or not re.search(rf"(?<![.>\w]){n}\b", body):
            continue
        if n in calls and (d := next(definitions(lines, n), None)):
            text = "\n".join(lines[d[0]:d[1] + 1])
            if d[1] - d[0] > 14 or len(text) > room:
                text = f"{lines[d[0]].strip()} ... {d[1] - d[0] + 1} lines"
            out.append(f"line {d[0] + 1}, defined in their file; {state(n)}:\n{text}")
        elif m := next((l for l in lines if n in l and re.match(rf"\s*#\s*define\s+{n}\b", l)), None):
            if not re.search(rf"#\s*define\s+{n}\b", ours):
                out.append(f"macro, not in our file: {m.strip()}")
        elif m := next((l for l in lines if n in l and len(l) < 400 and re.match(rf"\s{{0,4}}(?!return\b|extern\b|#)[\w:]+[\w\s*:<>]*\b{n}\s*(?:\[[^=;]*)?(?:=.*|;.*)$", l) and l.strip() not in body), None):
            if len(m) - len(m.lstrip()) <= 4 and "(" not in m.split("=")[0]:
                out.append(f"global: {m.strip()[:160]}")
        room -= len(out[-1]) if out else 0
        if room < 0:
            break
    return "\n### in the twin's file around it (a callee or global VC8 can see there changes the code here)\n" + "\n".join(dict.fromkeys(out)) if out else ""


def volatiles(path, body):
    """Their volatile declarations of names the body uses: the body itself does not show them."""
    names, out = set(re.findall(r"\w+", body)), []
    root = SAGA_PC / "src"
    for f in dict.fromkeys([path, *sorted(root.rglob("*.h"))]):
        if f.is_relative_to(root / "debug"):
            continue
        for i, l in enumerate(f.read_text(errors="replace").splitlines(), 1):
            if "volatile" in l and (m := re.search(r"\bvolatile\b.*?(\w+)\s*(?:\[[^\]]*\]\s*)*(?:=[^;]*)?;", l)) and m[1] in names and l.strip() not in body:
                out.append(f"{f.relative_to(root)}:{i}: {l.strip()}")
    return "\n### volatile over there, so also in ours\n" + "\n".join(out) if out else ""


def place(addr, file):
    """Where the row goes, or is, in its file."""
    path = ROOT / file
    if not file or not path.exists():
        return f"{file}: no such file yet"
    lines = path.read_text(errors="replace").splitlines()
    marks = [(int(m[2], 16), i + 1, m[1]) for i, l in enumerate(lines) if (m := MARK.match(l))]
    here = next(((n, kind) for a, n, kind in marks if a == addr), None)
    out = f"{path} ({len(lines)} lines)"
    if here:
        nxt = min((n for _, n, _ in marks if n > here[0]), default=len(lines) + 1)
        return f"{out}: {here[1]} at line {here[0]}\n" + "\n".join(lines[here[0] - 1:min(nxt - 1, here[0] + 150)])
    before = max((m for m in marks if m[0] < addr), default=None)
    after = min((m for m in marks if m[0] > addr), default=None)
    say = lambda m: f"{m[0]:#x} at line {m[1]}" if m else "nothing"
    return f"{out}: unwritten; goes after {say(before)}, before {say(after)}"


@functools.cache
def outline(file):
    """The file's types with their line ranges, so nobody reads its top to find one."""
    path = ROOT / file
    if not path.is_file():
        return ""
    lines = path.read_text(errors="replace").splitlines()
    out = dict.fromkeys(m[1] for l in lines if (m := re.match(r'#include\s+["<]([^">]+)', l)))
    types, i = [], 0
    while i < len(lines):
        m = re.match(r"(?:typedef\s+)?(?:struct|union|class|enum)\b\s*(?:__declspec\([^)]*\)+\s*)?(\w*)[^;()]*$", lines[i])
        if m and "{" in "".join(lines[i:i + 2]):
            end = next((k for k in range(i, len(lines)) if re.match(r"\}.*;", lines[k])), None)
            if end is not None:
                alias = re.match(r"\}\s*(\w+)\s*;", lines[end])
                types.append(f"{alias[1] if alias else m[1]} {i + 1}-{end + 1}")
                i = end
        i += 1
    text = "includes: " + (", ".join(out) or "none") + "\ntypes (line range): " + (", ".join(types) or "none")
    return text if len(text) < 2500 else text[:2500] + " ..."


def declared(facts, own, addr):
    """How src/ already declares what brief.py says the row calls and reads:
    one line each, and whether the row can use it as the file stands."""
    want = {int(a, 16) for a in re.findall(r"^    ([0-9a-f]{8}) ", facts, re.M)}
    want |= {int(a, 16) for l in facts.splitlines() if l.startswith("  globals:") for a in re.findall(r"0x([0-9a-f]+)", l)}
    mark = re.compile(r"^// (?:FUNCTION|STUB|GLOBAL|SYNTHETIC): LEGOBATMAN 0x([0-9a-fA-F]+)\n((?:.*\n){1,4})", re.M)
    found, text, headers = {}, {}, {}
    for f in sorted(p for e in ("*.cpp", "*.c", "*.h") for p in (ROOT / "src").rglob(e)):
        here = str(f.relative_to(ROOT))
        src = f.read_text(errors="replace")
        if here == own:
            text[own] = src
        if f.suffix == ".h":
            headers.setdefault(f.name, src)
        for m in mark.finditer(src):
            a = int(m[1], 16)
            if a in want and (a not in found or here == own):
                sig = re.split(r"[{;]", re.sub(r"^\s*//.*\n", "", m[2], flags=re.M))[0]
                found[a] = (here, " ".join(sig.split())[:200])
    out = []
    marks = [(int(m[2], 16), i + 1) for i, l in enumerate(text.get(own, "").splitlines()) if (m := MARK.match(l))]
    goes = next((n for a, n in marks if a == addr), None) or min((m for m in marks if m[0] > addr), default=(0, 10**9))[1]
    included, new = {}, [text.get(own, "")]
    while new:  # every header the file gets, by name
        names = {Path(n).name for n in re.findall(r'^#include\s+["<]([^">]+)', new.pop(), re.M)}
        for n in names & headers.keys() - included.keys():
            included[n] = headers[n]
            new.append(headers[n])
    for a in sorted(found):
        here, sig = found[a]
        name = re.search(r"(\w+)\s*\(", sig) or re.search(r"(\w+)(?:\[\w*\])*(?: =.*)?$", sig)
        method = "::" in sig.split("(")[0]  # its class declares it, wherever the body is
        decl = name and not method and re.compile(rf"^\w[^\n(=]*\b{name[1]}\b[^;{{]{{0,200}};", re.M)
        proto = decl and decl.search(text.get(own, ""))
        header = decl and next((n for n, t in included.items() if decl.search(t)), None)
        if proto:
            here, sig = own, " ".join(proto[0].split())[:200]
        if header:
            here = f"{header}, which your file includes"
        elif here == own:
            at = proto.start() if proto else next(m.start() for m in mark.finditer(text[own]) if int(m[1], 16) == a)
            line = text[own].count("\n", 0, at) + 1
            here = f"your file, line {line}" + (" (BELOW where this row goes: declare it above)" if line > goes and not method else "")
        elif not here.endswith(".h") and not method:
            here += " (NOT declared in your file)"
        out.append(f"{a:08x} {here}: {sig}")
    return "\n".join(out)


def define(names):
    """Whole definitions out of src/, from FILE if it has one, then headers; a bare declaration if there is no more."""
    first = [ROOT / n for n in names if "/" in n]
    names = [n for n in names if "/" not in n]
    files = sorted((p for e in ("*.h", "*.cpp", "*.c") for p in (ROOT / "src").rglob(e)),
                   key=lambda p: (p not in first, p.suffix != ".h", p))
    texts = [(f, f.read_text(errors="replace")) for f in files]
    for name in names:
        n, bare = re.escape(name), None
        body = re.compile(rf"^(?:typedef\s+)?(?:struct|union|class|enum)\s+(?:__declspec\([^\n]*\)\s*)?{n}\b[^;()\n]*\n?\{{|"
                          rf"^\w[^\n;=]*\b{n}\s*\([^;{{}}]*\{{", re.M)
        alias = re.compile(rf"^\}}\s*{n}\s*;", re.M)
        line = re.compile(rf"^(?:#define\s+{n}\b.*|(?!return\b)\w[^\n(=]*\b{n}\b[^{{}}]{{0,300}}?;)", re.M)
        for f, text in texts:
            if name not in text:
                continue
            if m := body.search(text):
                start = m.start()
            elif m := alias.search(text):
                start = max(text.rfind("\ntypedef", 0, m.start()), text.rfind("\nstruct", 0, m.start())) + 1
            else:
                bare = bare or ((m := line.search(text)) and (f, text, m))
                continue
            first_end = text.find("\n", start)
            end = first_end if "}" in text[start:first_end] else text.find("\n", text.find("\n}", start) + 1)
            break
        else:
            if not bare:
                print(f"## {name}: not in src/")
                continue
            f, text, m = bare
            start, end = m.span()
        got = text[start:end if end > 0 else None].splitlines()
        print(f"## {name}: {f.relative_to(ROOT)}:{text.count(chr(10), 0, start) + 1}")
        print("\n".join(got[:70]) + (f"\n[{len(got) - 70} more lines]" if len(got) > 70 else ""))


def siblings(addr):
    """Our own matched function most like this one, from build/sib.json (tools/siblings.py)."""
    path = ROOT / "build/sib.json"
    if not path.exists():
        return ""
    for name, _, best in json.loads(path.read_text()):
        if int(name[:8], 16) == addr and best["O"][0] >= 0.8:
            ratio, who, size = best["O"]
            fn, file = who.split("|")
            lines = (ROOT / file).read_text(errors="replace").splitlines()
            at = next((i + 1 for i, l in enumerate(lines) if re.match(rf"\s*// FUNCTION: LEGOBATMAN 0x0*{int(fn[:8], 16):x}\b", l, re.I)), None)
            if at is None:
                return ""
            end = next((k for k in range(at, len(lines)) if lines[k].startswith("}") or (k == at and lines[k].endswith("}"))), at)
            return f"0x{fn}, {file}:{at + 1}, {size} B, {ratio:.2f} alike and exact: start from its source\n" + "\n".join(lines[at:end + 1])
    return ""


@functools.cache
def theirs_scores():
    path = SAGA_PC / "matching.json"
    return json.loads(path.read_text())["functions"] if path.exists() else []


def theirs(r):
    """How far saga-pc got with the twin: whether its source is known to be right."""
    name = r.get("saga_pc_twin", "").rpartition(":")[0]
    m = re.search(r"([\w:~]+)\s*(?:\(|$)", name)
    if not m or not theirs_scores():
        return ""
    mangled = "?" + "@".join(reversed(m[1].split("::"))) + "@@"
    hits = [f for f in theirs_scores()
            if f["name"].split("(")[0].lstrip("_") == m[1].lstrip("_") or f["symbol"].startswith(mangled)]
    if not hits:
        return ""
    if any(f["status"] == "exact" for f in hits):
        return "exact in their game: the statements are right\n"
    return f"NOT exact in their game either ({max(f['objdiff_percent'] or 0 for f in hits):.1f}%): some spelling in it is wrong\n"


OUTLINED = set()  # files whose types this call has printed


def row(addr):
    r = tsv_row(addr)
    brief = [l[:160] for l in facts(addr).splitlines()]
    note = ROOT / f"brain/fn/{addr:08x}.md"
    print("\n".join(brief[:45]))
    print("\n## file\n" + place(addr, r.get("file", "")))
    if note.exists():
        print("\n## note\n" + note.read_text()[:5000])
    if types := outline(r.get("file", "")):
        shown = r["file"] in OUTLINED
        OUTLINED.add(r["file"])
        print("\n## types in the file\n" + ("as listed above for this file" if shown else types))
    if known := declared("\n".join(brief), r.get("file", ""), addr):
        print("\n## declared in src\n" + known)
    print("\n## twin\n" + (theirs(r) if r.get("ratio", "-") not in ("-", "") and float(r["ratio"]) >= 0.7 else "") + twin(r))
    if r.get("ratio", "-") not in ("-", "") and float(r["ratio"]) >= 0.75:
        print("\n## where the twin's own code differs from the original\n" + tool("twindiff", f"{addr:#x}", keep=10**6))
    if near := siblings(addr):
        print("\n## matched functions of ours with nearly the same code\n" + near)
    print("\n## original\n" + CODE.get(addr, "no code found"))
    rounds = Rounds(addr)
    rounds.known["fine"] = fine(r.get("file", ""))
    rounds.known["scores"], rounds.known["distances"] = [], []  # earlier rounds were on another body
    rounds.known["capped"] = True
    rounds.save()


def permuted(addr):
    """What the last free runs found: globals that are not `extern`, and the permuter's best edit if it still applies."""
    ran = ROOT / "build/statics.jsonl"
    for h in map(json.loads, ran.read_text().splitlines() if ran.exists() else []):
        if int(h["addr"], 16) == addr and h["after"] >= h["before"] + 1:
            how = {"def": "defined in this file (`T g;`)", "static": "`static T g` in this file"}.get(h["form"], f"written as {h['form']}")
            print(f"\n## with {' '.join(h['globals'])} {how} instead of `extern`: {h['before']} -> {h['after']}")
            if h["lost"]:
                print(f"All of them together break {' '.join(h['lost'])}, which matched: find out which one does, and leave it out.")
    patch = ROOT / f"build/permute/{addr:08x}.patch"
    if patch.exists() and not subprocess.run(["git", "apply", "--check", "-C1", patch], cwd=ROOT, capture_output=True).returncode:
        print(f"\n## tools/permute.py's best edit: {patch}\n"
              "It may change what the code does (a condition that is never true, say). Then it is only a hint: work out what the "
              "original does there and write that.\n" + "\n".join(patch.read_text(errors="replace").splitlines()[2:])[:2500])


def puzzle(addr):
    """A stub that is almost there: our body, its spots, and matched functions that have the original's code there."""
    r = tsv_row(addr)
    print(re.split(r"(?<=\n})\n", place(addr, r.get("file", "")))[0])
    note = ROOT / f"brain/fn/{addr:08x}.md"
    if note.exists():
        print("\n## note\n" + note.read_text()[:2500])
    print("\n## where ours differs from the original\n" + spots(addr)[:SHOWN])
    targets(addr)
    permuted(addr)
    print("\n## matched functions with the original's instructions at those spots\n" + tool("like", f"{addr:#x}", keep=5000))
    rounds = Rounds(addr)
    rounds.known["fine"] = fine(r.get("file", ""))
    rounds.known["scores"], rounds.known["distances"] = [], []
    rounds.known["capped"] = False  # here the calls of spell.py count, not the rounds
    rounds.save()


PAGE = 10500  # agent harnesses drop the middle of a long output, omp past 12 KB


def pages(addr, what, text=None):
    """The output of `row` or `puzzle` in pieces that arrive whole; `text` stores a new one."""
    path = ROOT / f"build/rows/{addr:08x}.{what}.txt"
    if text is not None:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
    out = [""]
    for l in path.read_text().splitlines(True):
        if len((out[-1] + l).encode()) > PAGE:
            out.append("")
        out[-1] += l
    return out


def rows(addrs, show=row):
    load(addrs)
    with contextlib.redirect_stdout(io.StringIO()) as buf:
        for a in addrs:
            show(a)
    what = show.__name__
    got = pages(addrs[0], what, buf.getvalue())
    print(got[0], end="")
    if len(got) > 1:
        print(f"[page 1 of {len(got)}. Get the rest now, one call each, all in one response: "
              + "; ".join(f"`lb.py page {addrs[0]:#x} {n}{' puzzle' * (what == 'puzzle')}`" for n in range(2, len(got) + 1)) + "]")


def broken(file):
    """The `// FUNCTION:`s of a file that do not match right now."""
    if not (ROOT / file).is_file():
        return []
    return sorted(set(re.findall(r"^DIFF\s+([0-9a-f]{8})", tool("manifest", "verify", "-s", file, keep=10**6), re.M)))


@functools.cache
def fine(file):
    """The `// FUNCTION:`s of a file that match before anyone edits it."""
    if not (ROOT / file).is_file():
        return []
    bad = broken(file)
    marks = map(MARK.match, (ROOT / file).read_text(errors="replace").splitlines())
    return sorted({f"{int(m[2], 16):08x}" for m in marks if m and m[1] == "FUNCTION"} - set(bad))


def score(addr):
    """(idiomscan's line, the score in its second column; 0 if it gave none)."""
    out = tool("idiomscan", f"{addr:#x}")
    m = re.search(rf"^{addr:08x}\s+(\d+(?:\.\d+)?)\s", out, re.M)
    return out, float(m[1]) if m else 0.0


SHOWN = 9000


def structure(addr):
    """(fingerprint.py's distance, None if it gave none; what it says to print of it).
    Its lines come in the order to fix them; the mnemonic counts are left to the spots."""
    out = tool("fingerprint", f"{addr:#x}", keep=40000).splitlines()
    for i, line in enumerate(out):
        if m := re.match(rf"{addr:08x}\s+group (\w)\s+distance\s+(\d+)", line):
            differ = [l[:200] for l in out[i + 1:] if l.startswith("  ") and not l.startswith("  mnemonics:")]
            if len(differ) > 14:
                differ[14:] = [f"  ... {len(differ) - 14} more: `tools/fingerprint.py {addr:#x}`"]
            return int(m[2]), "\n".join([f"structure: group {m[1]}, distance {m[2]}", *differ])
    return None, "structure: fingerprint.py gave none: " + " ".join(out[-3:])[:300]


def why(addr):
    rounds = Rounds(addr)
    if not rounds.settle() and rounds.known["scores"]:
        out = spots(addr)
        print("the file has not changed since your last look, so this is no new round; the same spots again:\n" + out[:SHOWN]
              + (f"\n[cut: `lb.py more {addr:#x}` has the rest]" if len(out) > SHOWN else ""))
        return
    line, pct = score(addr)
    print(line)
    if pct and pct < 100:
        distance, shape = structure(addr)
        if distance is None:
            distance = (rounds.known.get("distances") or [0])[-1]
        print(shape)
        print(rounds.verdict(pct, distance))
    if "fine" in rounds.known:
        now = [a for a in broken(str(rounds.src.relative_to(ROOT))) if a in rounds.known["fine"]]
        if now:
            print("YOUR EDIT BROKE A NEIGHBOUR that matched before: " + " ".join(now))
    rounds.save()
    if pct == 100:  # the score does not see which global or callee an instruction uses
        if bad := [l for l in tool("reloccheck", rounds.src.relative_to(ROOT), keep=10**6).splitlines() if l.startswith(f"BAD  {addr:08x}+")]:
            print("NOT DONE, a wrong global or callee:\n" + "\n".join(bad))
        return
    out = spots(addr)
    print(out[:SHOWN] + (f"\n[cut: fix these first; `lb.py more {addr:#x}` has the rest]" if len(out) > SHOWN else ""))
    if pct and pct >= 70:
        targets(addr)


def targets(addr):
    bad = [l for l in tool("targets", f"{addr:#x}", keep=40000).splitlines() if l.startswith("WRONG")]
    if bad:
        print("\nno score shows these, and they must be right too (calls out of order often mean blocks out of order):\n" + "\n".join(bad[:8])
              + (f"\n... {len(bad) - 8} more: `tools/targets.py {addr:#x}`" if len(bad) > 8 else ""))


def more(addr):
    rest = spots(addr)[SHOWN:]
    print((rest[:11000] or "`why` showed every spot") + ("\n[cut again: fix these first]" if len(rest) > 11000 else ""))


def asm(addr, start, stop="ffffffff"):
    start, stop = (int(x.lstrip("+"), 16) for x in (start, stop))
    out, size = [], 0
    for m in re.finditer(r"^([0-9a-f]{8})  [0-9a-f]+ +(\S.*)", tool("disasm", f"{addr:#x}", keep=10**6), re.M):
        at = int(m[1], 16) - addr
        if start <= at <= stop:
            jump = re.fullmatch(r"(j\w+) 0x([0-9a-f]+)", m[2])
            line = f"{at:x} " + (f"{jump[1]} +{int(jump[2], 16) - addr:#x}" if jump else m[2].replace("dword ptr ", ""))
            if (size := size + len(line) + 1) > 11000:
                out.append(f"[cut: go on with `lb.py asm {addr:#x} {at:x}`]")
                break
            out.append(line)
    print("\n".join(out))


def spots(addr):
    out = tool("whyline", f"{addr:#x}", keep=10**6)
    if errors := [l for l in out.splitlines() if re.search(r": (?:fatal )?error C\d+", l)]:  # not below pages of warnings
        return "\n".join(errors)
    out = re.sub(r"\bdword ptr \[", "[", out)
    out = re.sub(r"\b([bwq])(?:yte|ord|word) ptr \[", r"\1[", out)
    out = re.sub(r" ([+*-]) (?=[^\[\]\n]*\])", r"\1", out)
    out = re.sub(r" {2,}\|", " |", out)
    out, slots, moved = out.partition("\n== locals by stack slot")
    head, *found = re.split(r"\n(?=== spot )", "\n".join(l for l in out.splitlines() if l.strip()))
    head += slots + moved
    noise = [s for s in found if "(regstack)" in s.split("\n", 1)[0]]
    if len(out) > SHOWN and 0 < len(noise) < len(found):  # real differences first; registers follow from them
        found = [s for s in found if s not in noise] + ["== only registers or stack slots differ, one line per spot:"]
        for s in noise:
            pair = next((l for l in s.splitlines()[1:] if "*" in l), "")
            line = re.search(r"-> (\S+:\d+):", s)
            found.append(" ".join(pair.split()) + (f"  -> {line[1]}" if line else ""))
    return "\n".join([head, *found])


def end(files):
    files = [str(Path(f).resolve().relative_to(ROOT)) if Path(f).is_absolute() else f for f in files]
    if not files or any(not (ROOT / f).is_file() or not f.startswith("src/") for f in files):
        sys.exit("usage: lb.py end src/FILE...")  # with no file the checks below read the whole tree
    run("clang-format", "-i", *files)
    out = tool("manifest", "verify", "-s", *files, keep=10**6).splitlines()
    print("\n".join([l[:300] for l in out[:-1] if l.startswith(("DIFF", "LINT", "STUB-MATCH"))] + out[-1:]))
    for f in files:
        old = subprocess.run(["git", "show", f"HEAD:{f}"], cwd=ROOT, capture_output=True, text=True).stdout
        known = {int(m[2], 16) for m in map(MARK.match, old.splitlines()) if m}
        for m in map(MARK.match, (ROOT / f).read_text(errors="replace").splitlines()):
            if not m or m[1] != "STUB" or int(m[2], 16) in known:
                continue
            note = f"brain/fn/{int(m[2], 16):08x}.md"
            if not (ROOT / note).exists():
                print(f"NO NOTE  {m[2]}: a new stub needs {note}")
    print("\n".join(l for l in tool("reloccheck", *files, keep=10**6).splitlines()
                    if l.startswith(("BAD", "match: ")) or "bad in" in l or " error " in l))


def shell():
    """Start again inside the devshell when the compiler or a Python package is missing, as a plain shell has neither."""
    if shutil.which("wibo") and importlib.util.find_spec("pefile"):
        return
    if "LB1_LB" in os.environ or not shutil.which("nix"):
        sys.exit("lb.py: wibo or pefile missing: run it inside `nix develop` (docs/setup.md)")
    os.execvpe("nix", ["nix", "develop", str(ROOT), "--command", "python3", str(Path(__file__).resolve()), *sys.argv[1:]],
               dict(ENV, LB1_LB="1"))


if __name__ == "__main__":
    signal.signal(signal.SIGPIPE, signal.SIG_DFL)  # `| head` ends it quietly
    if len(sys.argv) < 3 or sys.argv[1] not in ("row", "puzzle", "page", "why", "more", "asm", "def", "end"):
        sys.exit(__doc__)
    shell()
    what, args = sys.argv[1], sys.argv[2:]
    if what == "def":
        define(args)
    elif what == "end":
        end(args)
    elif what == "row":
        rows([int(a, 16) for a in args])
    elif what == "puzzle":
        rows([int(a, 16) for a in args], puzzle)
    elif what == "asm":
        asm(int(args[0], 16), *args[1:3])
    elif what == "page":
        print(pages(int(args[0], 16), args[2] if len(args) > 2 else "row")[int(args[1]) - 1], end="")
    else:
        for a in args:
            {"why": why, "more": more}[what](int(a, 16))
