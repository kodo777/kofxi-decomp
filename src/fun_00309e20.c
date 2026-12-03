#include "symbols.h"

/* stage_copyIndexedVerts32 0x309E20, 96 bytes: whole-function inline asm (hand-written, addi/bne form) */
/* desc: Copies indexed quadwords into the vertex slots of 32-byte-stride triangle packets. */
void stage_copyIndexedVerts32(char *dst, char *base, unsigned short *idx, int n)
{
    __asm__ __volatile__(
        "daddu $8,$6,$0\n"
        "daddu $3,$7,$0\n"
        "1:\n"
        "lhu $6,0($8)\n"
        "addu $6,$6,$5\n"
        "lq $7,0($6)\n"
        "sq $7,16($4)\n"
        "lhu $6,2($8)\n"
        "addu $6,$6,$5\n"
        "lq $7,0($6)\n"
        "sq $7,48($4)\n"
        "lhu $6,4($8)\n"
        "addu $6,$6,$5\n"
        "lq $7,0($6)\n"
        "sq $7,80($4)\n"
        "addiu $4,$4,96\n"
        "addiu $8,$8,6\n"
        "addi $3,$3,-1\n"
        "bne $0,$3,1b\n"
        "nop\n"
        : : : "memory");
}
