# Rebuild of SLPS_256.60 from splat asm. Needs the original ELF at orig/SLPS_256.60 (not in git; README.md) for `split` and `verify`.
MAKEFLAGS += -r
.SUFFIXES:
#   make split    splat -> asm/, build/slps.ld, assets/ ; then patch un-assemblable lines (scripts/fix_asm.py)
#   make          assemble, link, objcopy -> build/slps.bin
#   make verify   sha256 of build/slps.bin vs the original ELF
# refuse to run while scripts/batch.sh is working (it owns asm/ and build/; a concurrent make split/build races it).
# batch.sh exports BATCH_RUNNING=1 for its own makes; override by hand with BATCH_RUNNING=1 make ...; read-only view: make status
ifndef BATCH_RUNNING
ifneq ($(shell [ -f build/batch.lock ] && kill -0 $$(cut -d' ' -f1 build/batch.lock) 2>/dev/null && echo y),)
ifeq ($(filter status nightly-% permute-%,$(MAKECMDGOALS)),)
$(error a batch is in progress (build/batch.lock). `make status` is read-only; wait for it to finish or stop it first)
endif
endif
endif
ORIG    ?= orig/SLPS_256.60
export ORIG                     # the scripts read the ELF from $$ORIG too (default orig/SLPS_256.60)
PY      := .venv/bin/python
AS      := mips64-linux-gnu-as -EL -march=r5900 -mabi=o64 -G0 -Iinclude
LD      := mips64-linux-gnu-ld -EL
OBJCOPY := mips64-linux-gnu-objcopy
ASMSRC  := $(shell find asm -name '*.s' -not -path 'asm/nonmatchings/*' 2>/dev/null)
ASMOBJS := $(patsubst asm/%.s,build/asm/%.s.o,$(ASMSRC))
CSRC    := $(wildcard src/*.c)
COBJS   := $(patsubst src/%.c,build/src/%.c.o,$(CSRC))
CCBUILD ?= mwcps2-3.0.1b198-051011
CFLAGS  ?= -O4,p -i $(CURDIR)/src -i $(CURDIR)/include
BINOBJS := build/assets/elfhdr.bin.o build/assets/tail.bin.o
OBJS    := $(ASMOBJS) $(COBJS) $(BINOBJS)

all: build/slps.bin

build/asm/%.s.o: asm/%.s
	@mkdir -p $(dir $@)
	$(AS) -o $@ $<

build/src/%.c.o: src/%.c src/symbols.h $(wildcard include/*.h) scripts/gap.sh $(wildcard config/gap_pad.tsv) $(wildcard config/size_small.txt)
	@mkdir -p $(dir $@)
	@if grep -q 'build/asm_inc' $<; then python3 -I scripts/inc_asm.py --src $<; fi
	scripts/gap.sh $(CCBUILD) $< $@ $(CFLAGS)
	@if grep -q 'build/asm_inc' $<; then python3 -I scripts/packtext.py $@; fi
	$(if $(filter $*,$(BSS_UNITS)),python3 -I scripts/bssplace.py obj $@)

# units owning a .bss range (config/cfiles.tsv): their statics are placed by name (scripts/bssplace.py; docs/TOOLS.md '.bss placement')
BSS_UNITS := $(shell python3 -I scripts/bssplace.py units)
$(foreach u,$(BSS_UNITS),build/src/$(u).c.o): config/cfiles.tsv config/symbol_addrs.txt scripts/bssplace.py

build/assets/%.bin.o: assets/%.bin
	@mkdir -p $(dir $@)
	$(OBJCOPY) -I binary -O elf32-tradlittlemips -B mips:5900 $< $@

# struct layout rows (config/struct_layout.tsv; scripts/layoutcheck.py, docs/TOOLS.md 'Struct tier'): CodeWarrior compiles their
# assertions before the link (a row that does not hold is an illegal constant expression); the port build checks them with gcc
build/layout/mwcc.ok: $(wildcard config/struct_layout.tsv) src/symbols.h $(wildcard include/*.h) scripts/layoutcheck.py scripts/gap.sh
	@mkdir -p build/layout
	@python3 -I scripts/layoutcheck.py gen build/layout/check_mwcc.c
	@scripts/gap.sh $(CCBUILD) build/layout/check_mwcc.c build/layout/check_mwcc.o $(CFLAGS) > build/layout/check_mwcc.log 2>&1 || { cat build/layout/check_mwcc.log; echo "struct layout check (CodeWarrior) FAILED: config/struct_layout.tsv"; exit 1; }
	@touch $@

build/slps.elf: $(OBJS) build/slps.ld scripts/align_pieces.py build/layout/mwcc.ok
	python3 -I scripts/align_pieces.py $(ASMOBJS)   # asm pieces: alignment from their start, empty sections 1 (no SUBALIGN on .main)
	$(LD) -m elf32ltsmip --no-check-sections -T build/slps.ld -T build/undefined_syms_auto.txt -T build/undefined_funcs_auto.txt -Map build/slps.map -o $@

build/slps.bin: build/slps.elf
	$(OBJCOPY) -O binary $< $@

verify: build/slps.bin
	@a=$$(sha256sum < $(ORIG)); b=$$(sha256sum < build/slps.bin); \
	  echo "original: $$a"; echo "rebuilt : $$b"; \
	  if [ "$$a" = "$$b" ]; then echo "MATCH: image is byte-identical"; python3 -I scripts/commitguard.py mark; else echo "DIFFERENT"; \
	  cmp $(ORIG) build/slps.bin | head -1; exit 1; fi

build/fp.tsv: scripts/fingerprint.py config/ghidra_starts.txt $(wildcard config/extra_starts.tsv config/false_starts.tsv)
	@mkdir -p $(@D)
	python3 -I scripts/fingerprint.py > $@

build/segments.tsv: build/fp.tsv scripts/segment.py
	python3 -I scripts/segment.py 0.995 > build/segment.log

build/labels.json: build/segments.tsv scripts/classify.py $(wildcard config/label_overrides.tsv)
	python3 -I scripts/classify.py

# game/library classification -> splat segments (config/splat.yaml is generated)
classify: build/labels.json

config/splat.yaml: config/splat.base.yaml config/cfiles.tsv build/labels.json scripts/gen_splat_yaml.py
	python3 -I scripts/gen_splat_yaml.py

split: build/fp.tsv config/splat.yaml calib/symbols.tsv
	python3 -I scripts/gen_symbol_addrs.py
	rm -f build/fix_asm_report.txt
	$(PY) -m splat split config/splat.yaml
	python3 -I scripts/fix_asm.py assemble
	python3 -I scripts/bssplace.py ld build/slps.ld
	touch build/split.stamp

# game-code progress: matched functions/bytes of the ~2,750 game functions (needs build/slps.bin, so it builds first)
progress: build/slps.bin build/labels.json
	python3 -I scripts/progress.py --json build/progress.json

# nightly unit (scripts/nightly.sh): usable while a batch runs.  make nightly-start [N=150] [HOURS=10] | nightly-stop | nightly-follow | nightly-status
N ?= 150
HOURS ?= 10
nightly-start:
	@scripts/nightly.sh start $(N) $(HOURS)
nightly-stop:
	@scripts/nightly.sh stop
nightly-follow:
	@scripts/nightly.sh follow
nightly-status:
	@scripts/nightly.sh status
# permuter only (no batch, no Claude calls): make permute-start [HOURS=10] [JOBS=3] | permute-stop  (unit kofxi-permute, scripts/permute_only.sh;
# JOBS >= 8 runs JOBS/4 functions in parallel at -j4 each, below 8 one function at -jJOBS; nightly-start keeps 3: it shares the CPU with builds)
JOBS ?= 3
permute-start:
	@scripts/nightly.sh permute-start $(HOURS) $(JOBS)
permute-stop:
	@scripts/nightly.sh permute-stop
# make permute-status [DAY=YYYY-MM-DD]: turns done/left, what is running (elapsed, best score), today's finds and ports waiting, finds/hour this week (read-only)
permute-status:
	@python3 -I scripts/permstatus.py $(if $(DAY),--day $(DAY))
.PHONY: nightly-start nightly-stop nightly-follow nightly-status permute-start permute-stop permute-status

# native-vs-original check of the matched fight-path functions (config/native_fightpath.txt; docs/PORT.md 'Native checks'; ~9 min)
native-fight:
	@scripts/native_fight.sh
.PHONY: native-fight

# compile every nonmatching/ attempt (run after every struct/naming pass: header changes can break saved attempts)
check-nonmatching:
	@python3 -I scripts/check_nonmatching.py
.PHONY: check-nonmatching

# read-only progress (no build, safe during a batch)
status:
	@python3 -I scripts/progress.py --ro

# objdiff: original-code objects per C unit + objdiff.json (objdiff itself is not installed here)
objdiff-targets: build/labels.json
	python3 -I scripts/gen_target_objs.py
	python3 -I scripts/gen_objdiff.py

clean:
	rm -rf build/asm build/assets build/slps.elf build/slps.bin build/slps.map

.PHONY: status all verify split clean classify progress objdiff-targets
