#!/usr/bin/env bash
# Real-hardware float harness: build build/hwfloat/hwfloat.elf (console) and hwfloat-pcsx2.elf (docs/PORT.md 'Real-hardware float test harness').
#   scripts/hwfloat/build.sh [--with-b] [--suite v2|table|roll] [MODEL]   suite table: build/hwfloat/table/ (the float table, result
#                                                 hwfloat_table_MODEL.bin; docs/PORT.md 'Float table'); roll: build/hwfloat/roll/
#                                                 (the roll check, hwfloat_roll_MODEL.bin). MODEL goes into the result header and file name (default SCPH-50000); --with-b also builds
#                                                 hwfloat-B.elf (IOP reset + wLaunchELF_ISR's USB modules, build/hwfloat/wle-irx/)
#   scripts/hwfloat/build.sh --unpack       unpack tools/dl/ps2dev-ubuntu-latest.tar.gz into tools/ps2dev/ after checking its sha256
# The toolchain is the prebuilt ps2dev release (github.com/ps2dev/ps2dev, release "latest", asset ps2dev-ubuntu-latest.tar.gz,
# 275231997 bytes; approved by the user 2026-12-28, digest taken from the GitHub API). It is used only if tools/ps2dev/.kofxi-sha256
# records the pinned hash, written by --unpack after checking the archive. The ELF holds game bytes: it stays in build/.
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
PS2DEV_SHA256=291d0876379c54387214532c376e3d612ec48be799717740cf56425af5df9dfa
TARBALL=tools/dl/ps2dev-ubuntu-latest.tar.gz
die() { echo "build.sh: $*" >&2; exit 2; }

if [ "${1:-}" = --unpack ]; then
  [ -f "$TARBALL" ] || die "$TARBALL missing (download it from the release named above)"
  h=$(sha256sum "$TARBALL" | cut -d' ' -f1)
  [ "$h" = "$PS2DEV_SHA256" ] || die "$TARBALL sha256 $h, pinned $PS2DEV_SHA256: not unpacked"
  d=$(readlink -f tools)/ps2dev; [ -e "$d" ] && die "$d exists: remove it first"
  tar xzf "$TARBALL" -C "$(readlink -f tools)"
  echo "$PS2DEV_SHA256" > "$d/.kofxi-sha256"; echo "unpacked to $d"; exit 0
fi
WITH_B=0; [ "${1:-}" = --with-b ] && { WITH_B=1; shift; }
SUITE=v2; [ "${1:-}" = --suite ] && { SUITE=${2:-}; shift 2; }
case $SUITE in v2) O=build/hwfloat; TAG=;; table) O=build/hwfloat/table; TAG=table_;; roll) O=build/hwfloat/roll; TAG=roll_;; *) die "suite '$SUITE': v2, table or roll";; esac
MODEL=${1:-SCPH-50000}
[[ $MODEL =~ ^[A-Za-z0-9-]{1,15}$ ]] || die "model '$MODEL': letters, digits and '-', at most 15"
PS2DEV=$(readlink -f tools/ps2dev 2>/dev/null) || die "tools/ps2dev missing: scripts/hwfloat/build.sh --unpack"
[ "$(cat "$PS2DEV/.kofxi-sha256" 2>/dev/null)" = "$PS2DEV_SHA256" ] || die "$PS2DEV/.kofxi-sha256 does not record the pinned archive: rerun --unpack"
PS2SDK=$PS2DEV/ps2sdk; B=$PS2DEV/ee/bin/mips64r5900el-ps2-elf
mkdir -p $O

python3 -I scripts/hwfloat/gen.py $O --suite $SUITE
# stubs: assembled and linked at STUB_BASE, offsets from nm
$B-as -march=r5900 -G0 -o $O/stubs.o $O/stubs.S
$B-ld -Ttext=0x01800000 -e 0x01800000 -o $O/stubs.elf $O/stubs.o
$B-objcopy -O binary -j .text $O/stubs.elf $O/stubs.bin
$B-nm $O/stubs.elf | awk '$2 ~ /^[tT]$/' > $O/stubs.sym
python3 -I scripts/hwfloat/gen.py $O --suite $SUITE --pack

# wLaunchELF_ISR's precompiled IOP modules (github.com/israpps/wLaunchELF_ISR commit 74550d86c08b, iop/__precompiled/: ps2sdk
# builds from 2023), copied by hand to build/hwfloat/wle-irx/ (never committed); their sha256 pinned here
WLE_SHA256='d658f84662f3e23b468d5c84f18c7f2c53e320068cdbd744ed48730fbba3831b  bdm.irx
d10d9b45ffe01347ed91fbc30ee17de569f0fe23a85dd53cb58e6fd73352c9d1  bdmfs_fatfs.irx
08f5b20c70d1498f8cd735a4803b5f30e09f378a201b739ad0954681bdf1aa23  usbmass_bd.irx
1c1b42414fb4c894c57a26538074a5d75dc5e8dfe84d79f8bfc28964db8b0504  iomanX.irx
a40e4b4ba0b5424067ebac533a4fc676f99090e681fc5afba50465248694a94a  fileXio.irx'
[ $WITH_B = 0 ] || (cd build/hwfloat/wle-irx 2>/dev/null && echo "$WLE_SHA256" | sha256sum -c --quiet -) || die "build/hwfloat/wle-irx/: missing or not the pinned wLaunchELF_ISR modules (docs/PORT.md)"
# blobs: cases.bin and game.bin; for build B also the IOP modules for the USB output
{
  echo '  .section .rodata'
  for f in cases game; do printf '  .align 4\n  .globl %s_bin\n%s_bin:\n  .incbin "%s"\n  .align 2\n  .globl %s_bin_size\n%s_bin_size: .word . - %s_bin\n' $f $f "$(readlink -f $O/$f.bin)" $f $f $f; done
} > $O/blobs.S
[ $WITH_B = 0 ] || {
  echo '  .section .rodata'
  # build B: wLaunchELF_ISR's precompiled modules (build/hwfloat/wle-irx/, local only, pinned below) and ps2sdk's usbd
  for m in iomanX fileXio bdm bdmfs_fatfs usbmass_bd usbd; do
    if [ $m = usbd ]; then f=$PS2SDK/iop/irx/usbd.irx; else f=$(readlink -f build/hwfloat/wle-irx/$m.irx); fi
    printf '  .align 4\n  .globl %s_irx\n%s_irx:\n  .incbin "%s"\n  .align 2\n  .globl %s_irx_size\n%s_irx_size: .word . - %s_irx\n' $m $m "$f" $m $m $m
  done
} > $O/blobs-b.S
# the ps2sdk linkfile with the ELF moved to 0x01000000 (0x100000-0x400000 stay free for the game ranges); heap 1 MB
sed 's/\.text 0x00100000:/.text 0x01000000:/' $PS2SDK/ee/startup/linkfile > $O/linkfile
grep -q '.text 0x01000000:' $O/linkfile || die "linkfile: .text address not replaced"
CF="-D_EE -G0 -O2 -Wall -I$PS2SDK/ee/include -I$PS2SDK/common/include"
$B-gcc -G0 -c $O/blobs.S -o $O/blobs.o
[ $WITH_B = 0 ] || $B-gcc -G0 -c $O/blobs-b.S -o $O/blobs-b.o
rm -f $O/hwfloat-A.elf; [ $WITH_B = 1 ] || rm -f $O/hwfloat-B.elf
# ELFs from the same cases.bin: hwfloat.elf for the console (build A, the one that worked on the SCPH-50000 on 2026-12-28: no IOP reset,
# the launcher's USB drivers; result to mass:/ only, never a memory card), optionally hwfloat-B.elf (IOP reset + wLaunchELF_ISR's
# modules), and hwfloat-pcsx2.elf for the emulator (no file output compiled in: pcsx2run.py reads the result over PINE)
VARIANTS="A pcsx2"; [ $WITH_B = 0 ] || VARIANTS="A B pcsx2"
for v in $VARIANTS; do
  XB=()
  case $v in
    A) elf=$O/hwfloat.elf; X=("-DMODEL=\"$MODEL\"" "-DUSB_MODE='A'" "-DFILE_TAG=\"$TAG\"");;
    B) elf=$O/hwfloat-B.elf; X=("-DMODEL=\"$MODEL\"" "-DUSB_MODE='B'" "-DFILE_TAG=\"$TAG\""); XB=($O/blobs-b.o);;
    pcsx2) elf=$O/hwfloat-pcsx2.elf; X=('-DMODEL="PCSX2"' -DNO_FILE_OUTPUT);;
  esac
  $B-gcc $CF "${X[@]}" -c scripts/hwfloat/harness.c -o $O/harness-$v.o
  $B-gcc -T$O/linkfile -L$PS2SDK/ee/lib -Wl,-zmax-page-size=128 -Wl,--defsym,_heap_size=0x100000 -o $elf \
    $O/harness-$v.o $O/blobs.o "${XB[@]}" -lfileXio -lpatches -ldebug
  # layout check: the ELF and its heap below STUB_BASE, nothing below 0x01000000
  end=$($B-nm $elf | awk '$3=="_end"{print $1}')
  [ $((0x$end + 0x100000)) -lt $((0x01800000)) ] || die "$elf: _end 0x$end + heap reaches STUB_BASE"
  lo=$($B-readelf -lW $elf | awk '$1=="LOAD"{print $3}' | sort | head -1)
  [ $((lo)) -ge $((0x01000000)) ] || die "$elf: a segment loads at $lo, below 0x01000000"
  echo "built $elf ($(stat -c %s $elf) bytes, _end 0x$end)"
done
echo "model $MODEL; cases.bin $(sha256sum $O/cases.bin | cut -c1-16)"
