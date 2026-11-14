#include "symbols.h"
#include "actor.h"
#include "challenge.h"

extern int FUN_001684e0(Actor *a, char *s, int n, int z);
extern void FUN_001699a0(Actor *a);
extern unsigned char FUN_0018a630(int a, int b);
extern void FUN_001899b0(Actor *a, int b, int c);
extern char s_362a30[];
extern char s_362970[];
extern char s_3628c0[];

/* FUN_001699c0 0x1699C0, 784 bytes */
unsigned short FUN_001699c0(Actor *a)
{
    unsigned short s0 = 0xffff;

    if (a->flags494 & 0x200) {
        if (a->flags494 & 0x400) {
            if (*(signed char *)((char *)a + 0x4f1) >= 0) {
                s0 = FUN_001684e0(a, s_362a30, 8, 0);
            } else if (*(signed char *)((char *)a + 0x4f2) >= 0) {
                s0 = FUN_001684e0(a, s_362970, 8, 0);
            } else if (*(signed char *)((char *)a + 0x4f3) >= 0) {
                s0 = FUN_001684e0(a, s_3628c0, 7, 0);
            }
            if (!(a->flags494 & 0x8000000)) {
                unsigned int w = a->w4a0;
                if (w & 1) {
                    *(short *)((char *)a + 0x39a) = 0;
                    *(short *)((char *)a + 0x39c) = 0;
                    FUN_001699a0(a);
                    s0 = 0x3d;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 8;
                    }
                } else if (w & 2) {
                    *(short *)((char *)a + 0x39a) = 0;
                    *(short *)((char *)a + 0x39c) = 0;
                    FUN_001699a0(a);
                    s0 = 0x3e;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 8;
                    }
                } else if (w & 4) {
                    *(short *)((char *)a + 0x39a) = 0;
                    *(short *)((char *)a + 0x39c) = 0;
                    FUN_001699a0(a);
                    s0 = 0xa7;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 4;
                    }
                } else if (w & 8) {
                    *(short *)((char *)a + 0x39a) = 0;
                    *(short *)((char *)a + 0x39c) = 0;
                    *(unsigned char *)((char *)a + 0x507) = FUN_0018a630((a->id & 0xc) >> 2, 0);
                    FUN_001699a0(a);
                    s0 = 0x46;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 2;
                    }
                } else if (w & 0x10) {
                    *(short *)((char *)a + 0x39a) = 0;
                    *(short *)((char *)a + 0x39c) = 0;
                    *(unsigned char *)((char *)a + 0x507) = FUN_0018a630((a->id & 0xc) >> 2, 1);
                    FUN_001699a0(a);
                    s0 = 0x46;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 2;
                    }
                }
            }
        }
    }
    if (s0 != 0xffff) {
        *(short *)((char *)a + 0x39a) = 0;
        *(short *)((char *)a + 0x39c) = 8;
        FUN_001899b0(a, 1, 8);
    }
    return s0;
}
