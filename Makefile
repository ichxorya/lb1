# LB1 — see docs/setup.md for what each tool is and where it comes from.

# --- inputs ------------------------------------------------------------------
ORIG        ?= orig
EXE         ?= $(ORIG)/LEGOBatman.exe
SHA1SUM     ?= sha1sum

# --- ghidra ------------------------------------------------------------------
# Manual installs: set GHIDRA_INSTALL_DIR to the dir containing ghidraRun and
# support/. nix develop exports ANALYZE_HEADLESS and GHIDRA_RUN directly.
GHIDRA_PROJ      ?= ghidra
GHIDRA_NAME      ?= lb1
ANALYZE_HEADLESS ?= $(GHIDRA_INSTALL_DIR)/support/analyzeHeadless
GHIDRA_RUN       ?= $(GHIDRA_INSTALL_DIR)/ghidraRun
SCRIPTS          := tools/ghidra
STATS             = $(GHIDRA_PROJ)/$(notdir $(EXE)).stats.tsv
# what the repo knows, for the scripts (tools/ghidra/prepare.py), and the
# pseudo-C ghidra-sync writes of every unmatched function
KNOWN_DIR        := $(abspath build/ghidra)
KNOWN            := $(KNOWN_DIR)/known.tsv
GHIDRA_C         := $(abspath build/ghidra-c)

# --- compiler (tools/vc8.sh) -------------------------------------------------
TOOLCHAIN ?= toolchain
VC8       ?= $(TOOLCHAIN)/vc8
WINSDK6   ?= $(TOOLCHAIN)/winsdk6
VC8_VER   := 8.0.50727.762

# --- Function ID -------------------------------------------------------------
FID_DIR := /fid/vc8/$(VC8_VER)/mt
FIDB    := $(GHIDRA_PROJ)/vc8.fidb
LANG_ID := x86:LE:32:default

# =============================================================================
all: verify

# orig/LEGOBatman.exe is the build we match
verify:
	$(SHA1SUM) -c $(ORIG)/checksum.sha1

# fetch + verify the August 2007 DirectX SDK (headers + x86 libs) into $(TOOLCHAIN)/dxsdk
dxsdk:
	LB1_TOOLCHAIN=$(abspath $(TOOLCHAIN)) tools/dxsdk.sh

# compile every annotated function in src/ and diff it against orig/ (FUNC=0x... for one)
match:
	tools/match.py $(FUNC)

# check src/ against tools/symbols/manifest.tsv, as CI does (no exe needed):
# this is the judge, see docs/pipeline.md
check:
	tools/manifest.py verify -s

# same, verbose: side-by-side disassembly even for matches
match-v:
	tools/match.py -v $(FUNC)

# clang-format every file under src/ (.clang-format pins the style)
fmt:
	find src \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \) -exec clang-format -i {} +

# fail if anything under src/ is not formatted (what CI will run)
fmt-check:
	find src \( -name "*.c" -o -name "*.cpp" -o -name "*.h" \) -exec clang-format --dry-run -Werror {} +

# start a function (FUNC=0x... or a random easy todo): pick its file, insert
# saga's body (or a TODO), try to match
new:
	tools/new.py $(or $(FUNC),random) $(NAME)

# the todo functions most ready to match, and why (N=15)
next:
	tools/brief.py --next $(N)

# everything known about one function before you start (FUNC=0x...)
brief:
	tools/brief.py $(FUNC)

# run the game under wine from play/ (outside Steam): windowed WINDOW=1280x720 by
# default, FULLSCREEN=1 [RES=1920x1080]; WINE=, D3DX9_DLL=, DXVK=0 to use your own
# (all settings: tools/play.sh help)
play:
	tools/play.sh run

play-setup: verify
	tools/play.sh setup

# the game running on our code: src/ linked into a copy of the exe, the original
# bytes of matched functions erased (CRASH=1 stops at the first undecompiled
# function the last run didn't need; STUBS=0; SKIP=0x...,0x...)
hybrid: verify
	tools/hybrid.py $(if $(CRASH),--crash) $(if $(filter 0,$(STUBS)),--no-stubs) $(if $(SKIP),--skip $(SKIP))
	GAME_EXE=LB1.exe tools/play.sh run

# fetch + verify the VC8 SP1 compiler into $(TOOLCHAIN)/ (override: LB1_TOOLCHAIN)
vc8:
	LB1_TOOLCHAIN=$(abspath $(TOOLCHAIN)) tools/vc8.sh

# --- ghidra ------------------------------------------------------------------
# build the project from scratch (read-only on the exe; GUI closed): import and
# auto-analyze $(EXE) with every start src/ knows, FID, then ghidra-sync.
# EXE=orig/LEGOBatmanDemo.exe only imports the demo, as a second program.
ghidra-import: verify ghidra-check
ifeq ($(notdir $(EXE)),LEGOBatman.exe)
	tools/ghidra/prepare.py $(KNOWN_DIR)
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-import $(EXE) -overwrite \
		-scriptPath $(SCRIPTS) -preScript PreAnalysis.java $(KNOWN) \
		-postScript FixBounds.java $(KNOWN)
	[ -f "$(FIDB)" ] || $(MAKE) fid-import fid-build
	$(MAKE) fid-apply
	$(MAKE) ghidra-sync
else
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-import $(EXE) -overwrite \
		-scriptPath $(SCRIPTS) -preScript PreAnalysis.java \
		-postScript DumpStats.java $(STATS)
endif

# bring the imported project up to date with src/ and the name tables (after a
# pull; GUI closed), and write $(GHIDRA_C)
ghidra-sync: verify ghidra-check
	tools/ghidra/prepare.py $(KNOWN_DIR)
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME)/types \
		-import $(KNOWN_DIR)/types.dll -overwrite -noanalysis \
		-scriptPath $(SCRIPTS) -postScript ApplyPdb.java $(abspath $(KNOWN_DIR))/types.pdb
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-process LEGOBatman.exe -noanalysis \
		-scriptPath $(SCRIPTS) \
		-preScript FixBounds.java $(KNOWN) \
		-preScript ApplyKnown.java $(KNOWN) /types/types.dll \
		-postScript ExportC.java $(KNOWN) $(GHIDRA_C) \
		-postScript DumpStats.java $(STATS)

# open the project in the GUI
ghidra: ghidra-check
	$(GHIDRA_RUN) $(abspath $(GHIDRA_PROJ)/$(GHIDRA_NAME).gpr)

ghidra-check:
	@command -v "$(ANALYZE_HEADLESS)" >/dev/null && command -v "$(GHIDRA_RUN)" >/dev/null \
		|| { echo "ghidra not found: set GHIDRA_INSTALL_DIR (see docs/setup.md)" >&2; exit 1; }

# print progress and build the site + todo.md into build/site/, as CI
# publishes them (python3 -m http.server -d build/site). Reads tracked files
# only: the same numbers with or without an exe
progress:
	tools/progress.py --write

# maintainer, with the exe: regenerate every tracked file that is derived
# from it, from ghidra's dump, from the Mac binary or from src/
# (docs/pipeline.md has the list). No change afterwards = nothing was stale;
# otherwise commit what changed
refresh:
	@[ "$$($(SHA1SUM) < "$(EXE)" | cut -d' ' -f1)" = "$$(awk '$$2 == "orig/LEGOBatman.exe" { print $$1 }' orig/checksum.sha1)" ] \
	 || { echo "refresh: $(EXE) is not the exe orig/checksum.sha1 names"; exit 1; }
	@mkdir -p build
	@if [ -f "$(STATS)" ]; then tools/progress.py --functions "$(STATS)"; \
	 else echo "refresh: no $(STATS) (make ghidra-import), tools/symbols/functions.tsv left as it is"; fi
	@if [ -f "orig/donors/mac/LEGO Batman" ] && [ -f "$(STATS)" ]; then tools/macnames.py; \
	 else echo "refresh: no orig/donors/mac/LEGO Batman or no $(STATS) (make ghidra-import), tools/symbols/pc-names.csv left as it is"; fi
	tools/manifest.py generate
	tools/sagapc_match.py --names
	@if [ -f "$(STATS)" ]; then tools/linkmap.py > build/linkmap.md && mv build/linkmap.md docs/linkmap.md; \
	 else echo "refresh: no $(STATS) (make ghidra-import), docs/linkmap.md left as it is"; fi
	tools/progress.py --refresh
	@git status --short -- tools/symbols docs/linkmap.md

# once per clone: pre-commit hook (format + match check) and submodules that
# follow pull/checkout (ref/saga and ref/saga-pc stay on their pinned commits)
hooks:
	git config core.hooksPath tools/hooks
	git config submodule.recurse true

# --- Function ID: name the statically linked CRT in the game so it is skipped
fid: fid-import fid-build fid-apply

# 1. every .obj of the static CRT libs becomes a program under $(FID_DIR)
fid-import: ghidra-check
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME)$(FID_DIR) \
		-import $(VC8)/LIB/libcmt.lib $(VC8)/LIB/libcpmt.lib -recursive \
		-preScript FunctionIDHeadlessPrescript.java \
		-postScript FunctionIDHeadlessPostscript.java

# 2. hash them into $(FIDB) and attach it for the analyzer
fid-build: ghidra-check
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-process $(notdir $(EXE)) -noanalysis -readOnly \
		-scriptPath $(SCRIPTS) \
		-preScript BuildFid.java $(FIDB) $(FID_DIR) vc8 $(VC8_VER) mt $(LANG_ID)

# 3. run only the Function ID analyzer on $(EXE), dump stats again
fid-apply: ghidra-check
	$(ANALYZE_HEADLESS) $(GHIDRA_PROJ) $(GHIDRA_NAME) \
		-process $(notdir $(EXE)) -noanalysis \
		-scriptPath $(SCRIPTS) \
		-preScript ApplyFid.java $(FIDB) \
		-postScript DumpStats.java $(STATS)

.PHONY: all verify check progress refresh hooks new next brief play play-setup hybrid dxsdk match match-v fmt fmt-check vc8 ghidra-import ghidra-sync ghidra ghidra-check fid fid-import fid-build fid-apply
