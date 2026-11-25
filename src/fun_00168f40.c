#include "symbols.h"

extern int FUN_00171ab0(int a);
extern unsigned short FUN_00168420(int a);
extern unsigned char FUN_00168d30(int a);
extern unsigned char FUN_00168ce0(char *a);
extern unsigned short FUN_001684e0(char *a, int b, int c, int d);
extern void FUN_0018cc50(unsigned short a, int b, unsigned char c, char *d);

extern int g_362d50[][3];
extern int g_362d90[][3];

#pragma push
#pragma opt_rebuildconditionals off
/* FUN_00168f40 0x168F40, 352 bytes */
int FUN_00168f40(char *a)
{
    unsigned char s2 = 0;
    int s1;
    int s0;
    unsigned int f = *(unsigned int *)(a + 0x48C);
    if (f & 0x80) {
        s2 = 0;
    } else if (f & 0x100) {
        s2 = 1;
    } else if (f & 0x200) {
        s2 = 2;
    } else if (f & 0x400) {
        s2 = 3;
    } else if (f & 0x800) {
        s2 = 4;
    }
    if (*(int *)(a + 0x1C) != 0) {
        s1 = (unsigned char)FUN_00168ce0(a);
    } else {
        s1 = (unsigned char)FUN_00168d30(FUN_00168420(FUN_00171ab0(*(int *)(a + 0xDC))));
    }
    s0 = (unsigned short)FUN_001684e0(a, g_362d50[(unsigned char)s2][(unsigned char)s1], g_362d90[(unsigned char)s2][(unsigned char)s1], 0);
    if (*(int *)(a + 0x1C) == 0 && *(int *)(a + 0x24) == 0 && (unsigned short)s0 != 0xFFFF) {
        FUN_0018cc50(*(unsigned short *)(a + 0xEA), s1, s2, a);
    }
    return s0;
}
#pragma pop
