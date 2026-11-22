/* NON-MATCHING best attempt: best 91.5%: chain must start 'if (f & 0x80) { s2 = 0; } else if (f & 0x100)...' (fixes the shared lw 0x1c branch, 88.5->90.6); u8 s1 + u16 s0 locals fixed all s0/s1/s2 allocation (91.5). Left: target masks andi s1/s2 0xff only at the table index (order s1 then s2, a3=0 earlier) and passes s1/s2/s0 unmasked to FUN_0018cc50 and return; ours masks at the args/return. Next: int-typed s1/s2/s0 holding masked values with (unsigned char) casts at the index, or u8 params in FUN_0018cc50/u16 return type */
#include "symbols.h"

extern int FUN_00171ab0(int a);
extern unsigned short FUN_00168420(int a);
extern unsigned char FUN_00168d30(int a);
extern unsigned char FUN_00168ce0(char *a);
extern unsigned short FUN_001684e0(char *a, int b, int c, int d);
extern void FUN_0018cc50(unsigned short a, int b, int c, char *d);

extern int g_362d50[][3];
extern int g_362d90[][3];

/* FUN_00168f40 0x168F40, 352 bytes */
int FUN_00168f40(char *a)
{
    unsigned char s2 = 0;
    unsigned char s1;
    unsigned short s0;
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
        s1 = FUN_00168ce0(a);
    } else {
        s1 = FUN_00168d30(FUN_00168420(FUN_00171ab0(*(int *)(a + 0xDC))));
    }
    s0 =FUN_001684e0(a, g_362d50[s2][s1], g_362d90[s2][s1], 0);
    if (*(int *)(a + 0x1C) == 0 && *(int *)(a + 0x24) == 0 && s0 != 0xFFFF) {
        FUN_0018cc50(*(unsigned short *)(a + 0xEA), s1, s2, a);
    }
    return s0;
}
