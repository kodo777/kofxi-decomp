#include "symbols.h"

extern short D_00363EC0[];
extern short D_00363EC8[];
extern short D_00363ED0[];
extern short D_00363ED8[];
extern int FUN_00171ab0(int a);
extern unsigned short FUN_00171b30(int a, int b);
extern int FUN_0016a000(void *p);
extern int FUN_001601a0(void *p);
extern int FUN_00188930(void *p);

/* FUN_00188710 0x188710, 544 bytes */
int FUN_00188710(char *p)
{
    int s1;
    int r = 0;

    if (!(*(unsigned int *)(p + 0x49c) & 0x08000100)) {
        r = FUN_00171b30(FUN_00171ab0(*(int *)(p + 0xdc)), 1);
    }
    if (*(unsigned int *)(p + 0x494) & 1) {
        return -1;
    }
    if ((char)FUN_00188930(p)) {
        return -1;
    }
    if (!(short)FUN_001601a0(p + 0x268)) {
        return -1;
    }
    s1 = 0;
    if (*(unsigned int *)(p + 0x48c) & 0x20000000) {
        s1 = 1;
    }
    if (*(unsigned int *)(p + 0x48c) & 0x40000000) {
        s1 = 2;
    }
    *(unsigned char *)(p + 0x264) += 1;
    *(unsigned int *)(p + 0x49c) |= 0x40000;
    FUN_0016a000(p);
    if (*(unsigned int *)(p + 0x48c) & 0x380000) {
        unsigned short f = r;
        r = D_00363ED0[s1];
        if (f & 1) {
            r = D_00363ED8[s1];
        }
        *(unsigned int *)(p + 0x498) |= 2;
        FUN_001886c0(p);
        *(unsigned int *)(p + 0x498) &= ~2;
        return r;
    } else {
        unsigned short f = r;
        r = D_00363EC0[s1];
        if (f & 1) {
            if (*(unsigned int *)(p + 0x498) & 2) {
                r = D_00363ED8[s1];
                FUN_001886c0(p);
            }
            *(unsigned int *)(p + 0x498) &= ~2;
            return r;
        } else {
            r = D_00363EC8[s1];
            if (*(unsigned int *)(p + 0x498) & 2) {
                r = D_00363ED0[s1];
                FUN_001886c0(p);
            }
            *(unsigned int *)(p + 0x498) &= ~2;
            return r;
        }
    }
}
