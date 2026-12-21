/* NON-MATCHING best attempt: best 98.1%: only load order/delay-slot of prologue differs (target lw 0x20,0x2c,0xb8(s0),0x10, p=addu in beqz delay slot; ours lw 0x2c first). p as 16-byte-array pointer with f(s, p++) reproduces the s1 running-pointer pattern (char* += 0x10 gets folded to constant offsets). Tried decl order, base temp, p inside each branch (worse). */
#include "symbols.h"

/* FUN_0030bf50 0x30BF50, 272 bytes */
void FUN_0030bf50(int *a, int n)
{
    int *c = (int *)a[2];
    char *b = (char *)c[8];
    char *s = *(char **)(b + 0xB8);
    int (*p)[4] = (int (*)[4])((char *)c[11] + n * 0x60);
    if (*(int *)(*(char **)(b + 0x10) + 0x158) != 0) {
        FUN_00103ac8(s, p++);
        FUN_00103ac8(s + 0x30, p++);
        FUN_00103ac8(s + 0x60, p++);
        FUN_00103ac8(s + 0x90, p++);
        FUN_00103ac8(s + 0xC0, p++);
        FUN_00103ac8(s + 0xF0, p++);
    } else {
        FUN_00103ac8(s, p++);
        FUN_00103ac8(s + 0x20, p++);
        FUN_00103ac8(s + 0x40, p++);
        FUN_00103ac8(s + 0x60, p++);
        FUN_00103ac8(s + 0x80, p++);
        FUN_00103ac8(s + 0xA0, p++);
    }
}
