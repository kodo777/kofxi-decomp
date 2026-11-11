/* NON-MATCHING best attempt: best 98.1%: control flow/instrs identical, only s0/s1 swap (f vs idx/sel); int/uchar/ushort local types and 2D vs flat table index tried, target passes idx/sel to calls as plain moves */
#include "symbols.h"

extern int FUN_00171ab0(int a);
extern unsigned short FUN_00168420(int a);
extern unsigned char FUN_00168ce0(char *a);
extern int FUN_0016a000(char *a);
extern int FUN_001684e0(char *a, int b, int c, int d);
extern void FUN_0018cc50(int, int, int, void *);
extern int FUN_001886c0(char *p);

extern int g_362d50[][3];
extern int g_362d90[][3];

/* FUN_001690a0 0x1690A0, 368 bytes */
unsigned short FUN_001690a0(char *p)
{
    unsigned short r;
    int f;
    unsigned char idx;
    unsigned char sel;

    if (*(unsigned int *)(p + 0x498) & 0x20) {
        return 0xffff;
    }
    f = FUN_00168420(FUN_00171ab0(*(int *)(p + 0xdc))) & 0xffff;
    idx = FUN_00168ce0(p) & 0xff;
    FUN_0016a000(p);
    if (*(unsigned int *)(p + 0x48c) & 0x380000) {
        *(unsigned int *)(p + 0x498) |= 2;
    }
    if (*(unsigned int *)(p + 0x498) & 2) {
        if ((f & 0xffff) & 1) {
            sel = 3;
        } else {
            sel = 2;
        }
    } else if ((f & 0xffff) & 1) {
        sel = 0;
    } else if ((f & 0xffff) & 2) {
        sel = 0;
    } else {
        sel = 1;
    }
    r = FUN_001684e0(p, *(int *)(idx * 4 + (char *)g_362d50[sel]), *(int *)(idx * 4 + (char *)g_362d90[sel]), 0);
    if (r != 0xffff) {
        FUN_0018cc50(*(unsigned short *)(p + 0xea), idx, sel, p);
        FUN_001886c0(p);
    }
    *(unsigned int *)(p + 0x498) &= ~2;
    return r;
}
