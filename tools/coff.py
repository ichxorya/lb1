"""Read a COFF object's sections, relocations and symbols.

Stands in for lief.COFF, whose import alone took most of a tools/match.py run.
"""
import struct
from collections import namedtuple
from pathlib import Path

DIR32, REL32 = 0x06, 0x14  # IMAGE_REL_I386_*
STATIC = 3                 # IMAGE_SYM_CLASS_STATIC
NRELOC_OVFL = 0x01000000

Symbol = namedtuple("Symbol", "name value section_idx type storage_class")
Reloc = namedtuple("Reloc", "address symbol type")
Section = namedtuple("Section", "content relocations name flags")
Object = namedtuple("Object", "sections symbols")


def parse(path):
    data = Path(path).read_bytes()
    _, nsecs, _, symoff, nsyms, optsize, _ = struct.unpack_from("<HHIIIHH", data)
    strtab = symoff + 18 * nsyms

    symbols, by_index, i = [], {}, 0
    while i < nsyms:
        raw, value, section, type_, cls, aux = struct.unpack_from("<8sIhHBB", data, symoff + 18 * i)
        if raw[:4] == b"\0\0\0\0":
            start = strtab + int.from_bytes(raw[4:], "little")
            raw = data[start:data.index(b"\0", start)]
        sym = Symbol(raw.rstrip(b"\0").decode("utf-8", "replace"), value, section, type_, cls)
        symbols.append(sym)
        by_index[i] = sym
        i += 1 + aux

    sections = []
    for k in range(nsecs):
        size, ptr, rptr, _, nrel, _, flags = struct.unpack_from("<IIIIHHI", data, 20 + optsize + 40 * k + 16)
        if flags & NRELOC_OVFL and nrel == 0xffff:  # the first entry holds the real count
            nrel = struct.unpack_from("<I", data, rptr)[0] - 1
            rptr += 10
        relocs = [Reloc(at, by_index.get(s), t)
                  for at, s, t in struct.iter_unpack("<IIH", data[rptr:rptr + 10 * nrel])]
        name = data[20 + optsize + 40 * k:][:8].rstrip(b"\0").decode("utf-8", "replace")
        sections.append(Section(data[ptr:ptr + size] if ptr else bytes(size), relocs, name, flags))
    return Object(sections, symbols)
