/* NON-MATCHING best attempt: Original is hand asm (addi+bne zero,a1; bltzl; lq/sq). Whole-function CW asm gives byte-identical image but objdiff 99.4% since lui/addiu can't take %hi/%lo/@ha reloc of D_3C0720 in CW asm; plain C emits ld/sd pairs; asm-block-in-C reorders. Fix needs a way to emit hi/lo reloc in CW asm. */
#include "symbols.h"

/* FUN_00309e80 0x309E80, 64 bytes */
/* asm version: image byte-identical, objdiff 99.4% (lui/addiu use literal 0x3c/0x720, no D_3C0720 reloc) */
asm void FUN_00309e80(void)
{
    .set noreorder
    lui $3, 0x3c
    addiu $3, $3, 0x720
    lw $7, 44($4)
    bltzl $7, done
    nop
    lq $6, 0($3)
loop:
    sq $6, 32($4)
    sq $6, 80($4)
    sq $6, 128($4)
    addiu $4, $4, 144
    addi $5, $5, -1
    bne $0, $5, loop
    nop
    nop
done:
    jr $31
    nop
}
