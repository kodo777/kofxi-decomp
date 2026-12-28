# The native port (docs/PORT.md). From the repo root: `make -C port -j16` (or `make port`); output build/port/kofxi.
# Game C (src/, nonmatching/, port/game/fix/) is compiled unchanged for i386 with the fnstat rules (docs/PORT-STATCHECK.md);
# scripts/portgen.py turns what is left undefined into PS2-address data symbols and trapping stubs, gates the non-matching
# attempts and writes the code-pointer relocation table; port/ps2rt and port/platform are the runtime.
R      := $(abspath ..)
B      := $(R)/build/port
CC     := gcc
PY     := python3 -I
# game: gnu99 as written; floats PS2-exact through eefloat.c (FLOATS below), doubles SSE with the EE's layout and rounding rules; implicit declarations are errors (port_protos.h),
# so are a missing return value (return-mismatch, return-type: docs/PORT.md 'Rules'); other warnings go to the object's .warn file
# `long` is 64-bit under CodeWarrior's EE ABI (sizeof 8) and 32-bit here: game C is preprocessed, every plain `long` (not
# already `long long`) becomes `long long` in the preprocessed text, then compiled (-malign-double gives it the EE's 8-byte
# struct alignment). Game units include no system header but the compiler's <stdarg.h>. docs/PORT.md 'Rules'.
GAMECC    := -std=gnu99 -m32 -fno-pie -fno-pic -O2 -g -msse2 -mfpmath=sse -malign-double -fno-strict-aliasing -fwrapv \
             -frounding-math -ffp-contract=off -fno-builtin -fcommon -Werror=return-type -Werror=shift-count-overflow -Wno-error=int-conversion \
             -Wno-error=incompatible-pointer-types
GAMECPP   := -std=gnu99 -m32 -include $(R)/port/include/port_prelude.h -include $(R)/port/include/port_protos.h -I$(R)/src -I$(R)/include -MMD -MP
# integer literals with an L suffix (4L, 0x20000000L, 1UL) are rewritten to LL the same way: `4L << 32` is 0 with a 32-bit long
# (TEX0.TCC/CLD lost in 0x313590/0x314E40/0x315700: opaque transparent texels, 2026-12-24); float suffixes (1.0L) are left alone
LONGFIX   := perl -pi -e 'next if /^\#/; s/\blong(\s+long)?\b/long long/g; s/(?<![\w.])(0[xX][0-9A-Fa-f]+|[0-9]+)([uU]?)[lL]([uU]?)\b/$$1$$2LL$$3/g; s/\bunsigned\s+port_i128\b/port_u128/g; s/\bsigned\s+port_i128\b/port_i128/g'
HOSTFLAGS := -std=gnu11 -m32 -D_FILE_OFFSET_BITS=64 -D_TIME_BITS=64 -fno-pie -O2 -g -msse2 -mfpmath=sse -Wall -Wno-unused-function -I$(R)/port/ps2rt -I$(R)/include \
             -DPORT_ROOT='"$(R)"' -MMD -MP
LDFLAGS   := -m32 -no-pie -rdynamic -Wl,-Ttext-segment=0x40000000
LDLIBS    := -lm -lSDL3

# floats (docs/PORT.md 'Exact floats'; decision 2026-12-28: PS2-exact for all game C): every game unit is compiled -msoft-float
# (each float operation a libgcc call; the float calling convention is then the same in every game unit) and the calls are
# renamed per object to port/ps2rt/eefloat.c's EE-exact __ee_ functions; a unit listed in config/port_native_units.txt
# (human-only, empty so far) gets its __nat_ wrappers (the port's native SSE arithmetic) instead. Doubles and their conversions
# are native in both. FLOATS=native is a measurement build only, never shipped: `make -C port native-floats` builds
# build/port-native/kofxi with the hard-float SSE game code (docs/PORT.md 'Exact floats', measurement)
.DEFAULT_GOAL := all   # the floatsyms rule below comes before `all:`
FLOATS ?= exact
ifeq ($(FLOATS),exact)
GAMECC := $(filter-out -msse2 -mfpmath=sse,$(GAMECC)) -msoft-float
NATIVE_UNITS := $(shell grep -v '^\#' $(R)/config/port_native_units.txt 2>/dev/null)
SFOPS := addsf3 subsf3 mulsf3 divsf3 negsf2 eqsf2 nesf2 ltsf2 lesf2 gtsf2 gesf2 unordsf2 fixsfsi fixunssfsi fixsfdi fixunssfdi \
         floatsisf floatunsisf floatdisf floatundisf
DFOPS := extendsfdf2 truncdfsf2 adddf3 subdf3 muldf3 divdf3 negdf2 eqdf2 nedf2 ltdf2 ledf2 gtdf2 gedf2 unorddf2 fixdfsi fixunsdfsi \
         fixdfdi fixunsdfdi floatsidf floatunsidf floatdidf floatundidf
floatkind = $(if $(filter $(1),$(NATIVE_UNITS)),nat,ee)
FLOATFIX = && objcopy --redefine-syms=$(B)/floatsyms.$(call floatkind,$*.c) $@
$(B)/floatsyms.ee $(B)/floatsyms.nat: $(R)/port/Makefile
	@mkdir -p $(B)
	@{ for o in $(SFOPS); do echo "__$$o __ee_$$o"; done; for o in $(DFOPS); do echo "__$$o __nat_$$o"; done; echo "sqrtf __ee_sqrtf"; } > $(B)/floatsyms.ee
	@{ for o in $(SFOPS) $(DFOPS); do echo "__$$o __nat_$$o"; done; echo "sqrtf __nat_sqrtf"; } > $(B)/floatsyms.nat
FLOATDEP = $(B)/floatsyms.ee $(R)/config/port_native_units.txt
endif
UNITS  := $(shell cd $(R) && $(PY) scripts/portgen.py units)
GOBJS  := $(patsubst %.c,$(B)/gobj/%.o,$(UNITS))
PSRC   := $(wildcard ps2rt/*.c platform/*.c sdk/*.c sdk/pure/*.c cri/*.c net/*.c gs/*.c)
POBJS  := $(patsubst %.c,$(B)/obj/port/%.o,$(PSRC))
RECOMP := $(B)/obj/port/gen_recomp.o
POBJS  += $(RECOMP)
# probe build (docs/PORT.md 'Native checks'): `make -C port probe PROBE=NAME,...` builds build/port-probe/kofxi with each
# listed function's definition renamed __real_NAME and a trampoline NAME in front (scripts/probegen.py, port/tools/probe.c)
ifneq ($(PROBE),)
POBJS  += $(B)/obj/port/tools/probe.o $(B)/obj/port/probe_gen.o
PROBE_RENAME = && $(PY) $(R)/scripts/probegen.py rename '$(PROBE)' $@.i
endif
GEN    := $(B)/gen
GENC   := $(GEN)/stubs.c $(GEN)/relocs.c $(GEN)/names.c $(GEN)/attempts.c

all: $(B)/kofxi

$(B)/gobj/%.o: $(R)/%.c $(if $(PROBE),$(B)/probe.list) $(FLOATDEP)
	@mkdir -p $(dir $@)
	@$(CC) $(GAMECPP) -MT $@ -MF $(@:.o=.d) -DPORT_UNIT_$(basename $(notdir $<)) -E $< -o $@.i 2>$@.warn && $(LONGFIX) $@.i $(PROBE_RENAME) && \
	  $(CC) $(GAMECC) -x cpp-output -c $@.i -o $@ 2>>$@.warn $(FLOATFIX) || { grep -A3 'error' $@.warn; exit 1; }

# recompiled library functions (scripts/recomp.py; config/port_recomp.tsv): generated C, never committed
$(GEN)/recomp.c: $(R)/config/port_recomp.tsv $(R)/scripts/recomp.py $(PSRC)
	@mkdir -p $(GEN)
	cd $(R) && $(PY) scripts/recomp.py --out $@
$(RECOMP): $(GEN)/recomp.c
	@mkdir -p $(dir $@)
	$(CC) $(HOSTFLAGS) -w -c $< -o $@

$(B)/obj/port/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(HOSTFLAGS) -c $< -o $@
# the float table (docs/PORT.md 'Float table'): config/eefloat_table.txt (and the roll exceptions, config/eefloat_rolls.txt)
# as C for eefloat.c; without the file an empty table
# (every operation the model's). EEFLOAT_TABLE=path in the environment picks another table (tests)
EET_INC := $(B)/eefloat_table.inc
$(EET_INC): $(R)/scripts/eefloat_table_c.py $(R)/scripts/mipsdiff/eetable.py $(wildcard $(R)/config/eefloat_table.txt) $(wildcard $(R)/config/eefloat_rolls.txt)
	@mkdir -p $(dir $@)
	python3 -I $(R)/scripts/eefloat_table_c.py $@
$(B)/obj/port/ps2rt/eefloat.o: ps2rt/eefloat.c $(EET_INC)
	@mkdir -p $(dir $@)
	$(CC) $(HOSTFLAGS) -DEEFLOAT_TABLE_INC='"$(EET_INC)"' -c $< -o $@
# the rasterizer is ~98% of a demo-fight second (gprof, 2026-12-24); -O3 is +15% there with output identical to -O2
# (PORT_GSREC replay of frames 3960-4320 through gsreplay: every 10th frame and the final local memory; docs/PORT.md 'Speed')
GSOPT := -O3
$(B)/obj/port/gs/gs.o: HOSTFLAGS += $(GSOPT)

# the C units' own entry points count as function starts (scripts/cstarts.py), so the census follows the sources
$(GEN)/codeptrs.tsv: $(R)/scripts/portcensus.py $(R)/scripts/cstarts.py $(R)/config/port_relocs_review.tsv $(R)/build/labels.json $(R)/config/symbol_addrs.txt $(wildcard $(R)/src/*.c $(R)/nonmatching/*.c $(R)/port/game/fix/*.c)
	cd $(R) && $(PY) scripts/portcensus.py --summary
	$(if $(PROBE),@mkdir -p $(GEN) && cp $(R)/build/port/gen/codeptrs.tsv $@)

# portgen writes the gen sources and the final object list (attempts renamed and gated)
$(GEN)/stamp: $(GOBJS) $(POBJS) $(GEN)/codeptrs.tsv $(R)/scripts/portgen.py $(R)/config/symbol_addrs.txt $(R)/config/port_verified.tsv $(R)/config/port_standins.tsv $(R)/config/standin_forbidden.tsv $(R)/scripts/standin_check.py
	@mkdir -p $(GEN)
	$(file >$(GEN)/game_objs.txt,$(GOBJS))
	$(file >$(GEN)/plat_objs.txt,$(POBJS))
	cd $(R) && PORT_GEN=$(GEN) $(PY) scripts/portgen.py link $(GEN)/game_objs.txt $(GEN)/plat_objs.txt
	@touch $@

$(GEN)/%.o: $(GEN)/stamp
	$(CC) $(HOSTFLAGS) -w -c $(GEN)/$*.c -o $@

# struct layout rows (config/struct_layout.tsv; scripts/layoutcheck.py): asserted with the game units' rule (LONGFIX, -malign-double)
$(B)/layout.ok: $(wildcard $(R)/config/struct_layout.tsv) $(wildcard $(R)/include/*.h) $(R)/src/symbols.h $(R)/scripts/layoutcheck.py
	@mkdir -p $(B)
	@cd $(R) && $(PY) scripts/layoutcheck.py gen $(B)/layout_check.c
	@$(CC) $(GAMECPP) -E $(B)/layout_check.c -o $(B)/layout_check.i && $(LONGFIX) $(B)/layout_check.i && \
	  $(CC) $(GAMECC) -x cpp-output -fsyntax-only $(B)/layout_check.i || { echo "struct layout check (gcc) FAILED: config/struct_layout.tsv"; exit 1; }
	@touch $@

$(B)/kofxi: $(GEN)/stamp $(GENC:.c=.o) $(B)/layout.ok
	$(CC) $(LDFLAGS) -o $@ @$(GEN)/objects.txt $(GENC:.c=.o) $(GEN)/defsym.ld $(LDLIBS)
	@echo "built $@ ($$(grep -c '' $(GEN)/objects.txt) objects); $$(head -1 $(GEN)/report.txt)"

probe:
	@test -n "$(PROBE)" || { echo "probe: PROBE=NAME[,NAME...] is required"; exit 2; }
	$(MAKE) B=$(R)/build/port-probe PROBE='$(PROBE)' $(R)/build/port-probe/kofxi
ifneq ($(PROBE),)
$(B)/probe.list: FORCE
	@mkdir -p $(B)
	@echo '$(PROBE)' | cmp -s - $@ || echo '$(PROBE)' > $@
$(B)/obj/port/probe_gen.o: $(GOBJS) $(R)/scripts/probegen.py
	@mkdir -p $(dir $@)
	$(PY) $(R)/scripts/probegen.py gen '$(PROBE)' $(B)/gobj $(B)/obj/port/probe_gen.c
	$(CC) $(HOSTFLAGS) -c $(B)/obj/port/probe_gen.c -o $@
endif
FORCE:
.PHONY: probe FORCE
native-floats:
	$(MAKE) B=$(R)/build/port-native FLOATS=native $(R)/build/port-native/kofxi
.PHONY: native-floats

clean:
	rm -rf $(B)/obj $(B)/gobj $(GEN) $(B)/kofxi

-include $(GOBJS:.o=.d) $(POBJS:.o=.d)
.PHONY: all clean

# check 1 (docs/PORT.md): replays a PCSX2 GS dump (prepared by scripts/check1.py) through port/gs; no game code
gsreplay: $(B)/gsreplay
$(B)/gsreplay: tools/gsreplay.c gs/gs.c gs/gs.h
	@mkdir -p $(B)
	$(CC) $(HOSTFLAGS) $(GSOPT) -Igs tools/gsreplay.c gs/gs.c -o $@ -m32 -no-pie $(LDLIBS)
.PHONY: gsreplay

# GS read-back test: host-to-local, then local-to-host through the port's sceGsSetDefStoreImage/sceGsExecStoreImage; no game code
gsrbtest: $(B)/gsrbtest
	$(B)/gsrbtest
$(B)/gsrbtest: tools/gsrbtest.c gs/gs.c gs/gs.h sdk/graph.c sdk/pure/libgraph.c
	@mkdir -p $(B)
	$(CC) $(HOSTFLAGS) -Igs -Ips2rt tools/gsrbtest.c gs/gs.c sdk/graph.c sdk/pure/libgraph.c -o $@ -m32 -no-pie $(LDLIBS)
.PHONY: gsrbtest
