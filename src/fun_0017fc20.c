#include "symbols.h"
#include "scene.h"
#include "actor.h"

extern void FUN_0016abf0(char *p);
extern short FUN_0018a250(unsigned char x);
extern char *FUN_00162fc0(int a, int b);
extern void FUN_0014e3f0(int, int);

/* FUN_0017fc20 0x17FC20, 432 bytes */
void FUN_0017fc20(char *a0)
{
    int s1;
    char *s0;
    short r;
    unsigned char b;

    s0 = (char *)((int *)FUN_00189f20(*(unsigned int *)(*(char **)(a0 + 0x10) + 0xdc)))[4];
    if (*(unsigned short *)(s0 + 0xf2) == 0xffff) {
        return;
    }
    *(unsigned short *)(s0 + 0xf0) = *(unsigned short *)(s0 + 0xf2);
    FUN_0016abf0(s0);
    *(unsigned short *)(s0 + 0xf2) = 0xffff;
    if (g_settings.playStyle == 0) {
        r = FUN_0018a250((*(unsigned int *)(s0 + 0xdc) & 0xc) >> 2);
        b = *((unsigned char *)&g_sides[0].b05 + ((*(unsigned int *)(s0 + 0xdc) & 0xc) >> 2) * 0x248);
        if (b + r != 0) {
            if (!(*(int *)(s0 + 0x538) & 0x4000)) {
                FUN_0014e3f0(3, 0);
                *(unsigned int *)((char *)&g_sides[0].flags0c + ((*(unsigned int *)(s0 + 0xdc) & 0xc) >> 2) * 0x248) |= 2;
                *(char *)(s0 + 0x57c) = 60;
                for (s1 = 0; s1 < 2; s1++) {
                    char *p = FUN_00162fc0(*(int *)(s0 + 0xdc), s1 & 0xff);
                    if (p != 0) {
                        *(char *)(p + 0x57c) = 60;
                    }
                }
                *(int *)(s0 + 0x538) |= 0x4000;
            }
        } else if (!(g_1d4d918 & 0x20000)) {
            g_1d4d918 |= 0x20000;
        }
    } else if (!(g_1d4d918 & 0x20000)) {
        g_1d4d918 |= 0x20000;
    }
}
