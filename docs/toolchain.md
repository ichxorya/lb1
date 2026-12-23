# toolchain

The matching compiler, how it runs on Linux, and how to try the game.
`docs/recon.md` has the evidence for the versions named here.

## the compiler: VC8 (Visual C++ 2005 SP1)

`cl.exe` 14.00.50727.762, `link.exe` 8.00.50727.762.

The source is Microsoft-hosted: the *Windows SDK Update for Windows Vista*
(Feb 2007) DVD ISO, on download.microsoft.com with a published SHA-1. Its
compilers are the VS2005 SP1 ones, and it carries the SP1 CRT DLLs and the
Win32 headers and import libs.

```
make vc8            # tools/vc8.sh: download (1.2 GB), verify, extract, verify, smoke-test
```

It produces, in `toolchain/` (gitignored; `LB1_TOOLCHAIN=/elsewhere` to move it):

```
toolchain/vc8/      Bin/ (cl, c1, c1xx, c2, link, lib, ml, mspdb80 ...)
                    INCLUDE/ LIB/ (CRT headers, libcmt/libcpmt)
toolchain/winsdk6/  Include/ Lib/ (windows.h, kernel32.lib, d3d9.h ...)
```

Every load-bearing binary is pinned in `tools/compiler.sha256`, so two
contributors can prove they hold the same bytes. Compilers are not
redistributable, so the repo holds hashes, never the files.

One non-Microsoft file: `Bin/msvcr80.dll` is Wine's reimplementation (from
`encounter/winedll`, LGPL). Microsoft's own `msvcr80.dll` aborts with R6034
unless loaded through a side-by-side activation context, which wibo does not
implement. The Microsoft copy is kept as `msvcr80.dll.ms` for real Wine.

**DirectX SDK, August 2007** (the exe imports `d3dx9_35.dll`, first shipped in
that release): `make dxsdk` (`tools/dxsdk.sh`). Microsoft no longer hosts it;
the script downloads the original installer from the Internet Archive and
refuses it unless its SHA-1 is the one Microsoft published, i.e.
byte-identical to Microsoft's file. Headers and x86 libs land in
`toolchain/dxsdk/`; the build and clangd put them ahead of the Windows SDK.

## flags

`CFLAGS` in `tools/match.py` is the one place: `/O2 /Oy /GS /EHsc /MT /Gd /Gy
/Z7`. C files have no `/EHsc`, and the libvorbis sources in `src/lib/` mostly
build with `/GS-` (same file has the list).

## running it on Linux

**wibo** (in the devshell, static 1.3.0 release binary; nixpkgs' 0.6.14 lacks
kernel32 stubs VC8 needs). No prefix, no registry, starts instantly.
[decomp.me](https://decomp.me) runs MSVC on it too and has `msvc8.0p`, a
second opinion on a flag guess.

```
# $VC8 and $WINSDK6 are exported by the devshell
wibo $VC8/Bin/cl.exe /nologo /c /O2 /Oy /GS /EHsc /MT /Gd /Gy /Z7 \
     /I"Z:$VC8/INCLUDE" /I"Z:$WINSDK6/Include" \
     /Fo"Z:out.obj" "Z:in.cpp"
```

Guest paths are `Z:` + host path. **`/Zi` segfaults** (it spawns
`mspdbsrv.exe`, an RPC server wibo cannot host): use `/Z7`. `link.exe` is
untested under wibo.

**wine** (32-bit support needed) is the fallback for anything wibo cannot do.
Use the Microsoft `msvcr80.dll.ms` there; wine implements activation contexts.

## object-level diffs

`make match` compares bytes (`docs/pipeline.md`). When an object-against-object
view helps, `objdiff` is in the devshell and the ghidra-delinker-extension
exports a function range as COFF: select it, Relocation table synthesizer,
then Export Program. `llvm-objdump -d --x86-asm-syntax=intel` reads a `.obj`;
GNU objdump cannot. reccmp is not used (there is no linked exe to give it),
only its annotation grammar.

## trying the game

`make play` runs it under wine (`docs/setup.md`). Under Steam it runs with
Proton, with the prefix at `steamapps/compatdata/21000`:

- `PROTON_LOG=1 %command%` writes `~/steam-<appid>.log`.
- `WINEDLLOVERRIDES="dinput8=n,b" %command%` makes Proton load a
  `dinput8.dll` next to the exe before the builtin.

`make hybrid` runs the game on our code: `tools/hybrid.py` links `src/` into
`play/game/LB1.exe`, a copy of your exe with the bodies of matched functions
erased, stubs jumped to and everything else left as the original.
`play/game/lb1.log` gets the first call of every stub and original function
(`CRASH=1`, `STUBS=0`, `SKIP=0x...`; see the top of the script). A stub that
plays fine there is a hint that it behaves, not a state a function can be in:
only matching bytes count.
