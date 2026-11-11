#include "symbols.h"

extern int FUN_00171ab0(int a);
extern unsigned short FUN_00168420(int a);
extern unsigned char FUN_00168ce0(char *a);
extern int FUN_0016a000(char *a);
extern int FUN_001684e0(char *a, int b, int c, int d);
extern void FUN_0018cc50(int, unsigned char, unsigned short, void *);
extern int FUN_001886c0(char *p);

extern int g_362d50[][3];
extern int g_362d90[][3];

/* FUN_001690a0 0x1690A0, 368 bytes */
unsigned short FUN_001690a0(char *p)
{
    unsigned short r;
    unsigned short f;
    unsigned char idx;

    if (*(unsigned int *)(p + 0x498) & 0x20) {
        return 0xffff;
    }
    f = FUN_00168420(FUN_00171ab0(*(int *)(p + 0xdc)));
    idx = FUN_00168ce0(p);
    FUN_0016a000(p);
    if (*(unsigned int *)(p + 0x48c) & 0x380000) {
        *(unsigned int *)(p + 0x498) |= 2;
    }
    if (*(unsigned int *)(p + 0x498) & 2) {
        if (f & 1) {
            f = 3;
        } else {
            f = 2;
        }
    } else if (f & 1) {
        f = 0;
    } else if (f & 2) {
        f = 0;
    } else {
        f = 1;
    }
    r = FUN_001684e0(p, g_362d50[(unsigned char)f][idx], g_362d90[(unsigned char)f][idx], 0);
    if (r != 0xffff) {
        FUN_0018cc50(*(unsigned short *)(p + 0xea), idx, f, p);
        FUN_001886c0(p);
    }
    *(unsigned int *)(p + 0x498) &= ~2;
    return r;
}
