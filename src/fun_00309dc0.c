#include "symbols.h"

/* stage_copyIndexedVerts48 0x309DC0, 96 bytes: whole-function inline asm (hand-written, addi/bne form) */
/* desc: Copies indexed quadwords into the vertex slots of 48-byte-stride triangle packets. */
void stage_copyIndexedVerts48(char *dst, char *base, unsigned short *idx, int n)
{
    __asm__ __volatile__(
        "daddu $8,$6,$0\n"
        "daddu $3,$7,$0\n"
        "1:\n"
        "lhu $6,0($8)\n"
        "addu $6,$6,$5\n"
        "lq $7,0($6)\n"
        "sq $7,32($4)\n"
        "lhu $6,2($8)\n"
        "addu $6,$6,$5\n"
        "lq $7,0($6)\n"
        "sq $7,80($4)\n"
        "lhu $6,4($8)\n"
        "addu $6,$6,$5\n"
        "lq $7,0($6)\n"
        "sq $7,128($4)\n"
        "addiu $4,$4,144\n"
        "addiu $8,$8,6\n"
        "addi $3,$3,-1\n"
        "bne $0,$3,1b\n"
        "nop\n"
        : : : "memory");
}
