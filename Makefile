# Rebuild of SLPS_256.60 from splat asm. Needs analysis/work/SLPS_256.60 (not in git) for `split` and `verify`.
#   make split    splat -> asm/, build/slps.ld, assets/ ; then patch un-assemblable lines (scripts/fix_asm.py)
#   make          assemble, link, objcopy -> build/slps.bin
#   make verify   sha256 of build/slps.bin vs the original ELF
ORIG    := analysis/work/SLPS_256.60
PY      := .venv/bin/python
AS      := mips64-linux-gnu-as -EL -march=r5900 -mabi=o64 -G0 -Iinclude
LD      := mips64-linux-gnu-ld -EL
OBJCOPY := mips64-linux-gnu-objcopy
ASMOBJS := build/asm/sdk.s.o build/asm/game1.s.o build/asm/libs.s.o build/asm/game2.s.o build/asm/data/data.data.s.o build/asm/data/bss.bss.s.o
BINOBJS := build/assets/elfhdr.bin.o build/assets/tail.bin.o
OBJS    := $(ASMOBJS) $(BINOBJS)

all: build/slps.bin

build/asm/%.s.o: asm/%.s
	@mkdir -p $(dir $@)
	$(AS) -o $@ $<

build/assets/%.bin.o: assets/%.bin
	@mkdir -p $(dir $@)
	$(OBJCOPY) -I binary -O elf32-tradlittlemips -B mips:5900 $< $@

build/slps.elf: $(OBJS) build/slps.ld
	$(LD) -m elf32ltsmip --no-check-sections -T build/slps.ld -T build/undefined_syms_auto.txt -T build/undefined_funcs_auto.txt -Map build/slps.map -o $@

build/slps.bin: build/slps.elf
	$(OBJCOPY) -O binary $< $@

verify: build/slps.bin
	@a=$$(sha256sum < $(ORIG)); b=$$(sha256sum < build/slps.bin); \
	  echo "original: $$a"; echo "rebuilt : $$b"; \
	  if [ "$$a" = "$$b" ]; then echo "MATCH: image is byte-identical"; else echo "DIFFERENT"; \
	  cmp $(ORIG) build/slps.bin | head -1; exit 1; fi

split:
	rm -f build/fix_asm_report.txt
	$(PY) -m splat split config/splat.yaml
	python3 -I scripts/fix_asm.py assemble

clean:
	rm -rf build/asm build/assets build/slps.elf build/slps.bin build/slps.map

.PHONY: all verify split clean
