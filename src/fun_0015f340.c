#include "symbols.h"

extern void FUN_0015f6d0(char *a, int b, char *c, char *d, char *e, int f, char *g);
extern int FUN_0018d7c0(unsigned short a);
extern unsigned short *FUN_0018e360(unsigned short a, unsigned char b, unsigned char c);
extern unsigned short g_361d00[];

/* FUN_0015f340 0x15F340, 912 bytes */
int FUN_0015f340(char *p, int a1)
{
    char *s1 = p + 0x268;
    char *s0;
    unsigned short *e;
    unsigned short w;
    unsigned int t;
    int v;

    *(int *)(p + 0x270) &= ~0x30;
    callQueueB_clear();
    callQueueA_clear(p);
    v = *(int *)(s1 + 8);
    if (!(v & 0x49200)) {
      if (!(v & 0x200000)) {
        *(unsigned char *)(s1 + 0x19) &= 0x72;
        s0 = p + 0x314;
        if (*(unsigned short *)(s1 + 0x20) != 0xFFFF) {
            e = FUN_0018e360(*(unsigned short *)(p + 0xea), 1, *(unsigned short *)(s1 + 0x20));
            if (e == 0) {
                e = g_361d00;
            }
            t = e[0];
            *(unsigned char *)(s0 + 0x2c) = t >> 8;
            *(unsigned char *)(s0 + 0x2e) = t;
            *(unsigned char *)(s0 + 0x2d) = 0;
            t = e[1];
            *(short *)(s0 + 0x28) = (signed char)((t >> 8) & 0xff);
            *(short *)(s0 + 0x2a) = (signed char)(t & 0xff);
            *(short *)(s0 + 0x28) *= 2;
            *(short *)(s0 + 0x2a) *= 2;
            t = e[2];
            *(unsigned char *)(s0 + 0x2f) = t >> 8;
            *(unsigned char *)(s0 + 0x30) = t;
            *(unsigned char *)(s0 + 0x31) = *(unsigned short *)(s1 + 0x20);
        } else {
            signed char c = *(signed char *)(s0 + 0x31);
            if (c >= 0 && c < 4) {
                *(unsigned char *)(s1 + 0x1d) &= 0xEF;
                *(unsigned char *)(s0 + 0x8a) &= 0xEF;
            }
        }
        if (*(unsigned char *)(s1 + 0x14) >= *(unsigned char *)(s1 + 0x15)) {
            if (*(int *)(s1 + 8) & 8) {
                FUN_00193e90((unsigned short *)(p + 0x314));
                *(unsigned char *)(s1 + 0x14) = 0;
                *(unsigned char *)(s1 + 0x12) = 0;
                if (*(unsigned short *)(s1 + 0xe) & 0xC000) {
                    *(unsigned char *)(s1 + 0x12) = 0;
                    *(unsigned char *)(s1 + 0x13) += 1;
                }
                *(int *)(s1 + 8) &= ~8;
                *(int *)(s1 + 8) |= 0x10;
                *(int *)(p + 0x494) &= 0xFF810000 | 0xFFFF;
            } else {
                *(unsigned char *)(s1 + 0x14) = 0;
                *(unsigned char *)(s1 + 0x12) += 1;
                if (*(unsigned short *)(s1 + 0xe) & 0xC000) {
                    *(unsigned char *)(s1 + 0x12) = 0;
                    *(unsigned char *)(s1 + 0x13) += 1;
                }
            }
            *(int *)(s1 + 8) |= 0x20;
            FUN_0015f6d0(s1, FUN_0018d7c0(*(unsigned short *)(p + 0xea)), p + 0x29c, p, p + 0x314, a1, p);
            FUN_00193e80((unsigned short *)(p + 0x314));
        }
        if (*(unsigned short *)(s1 + 0x20) != 0xFFFF) {
            *(unsigned short *)(s1 + 0x20) = 0xFFFF;
            *(unsigned char *)(s1 + 0x1d) |= 0x10;
            *(unsigned char *)(s0 + 0x8a) |= *(unsigned char *)(s1 + 0x1d) & 0x10;
        }
        if ((*(unsigned char *)(s1 + 0x22) ^ *(unsigned char *)(s1 + 0x1b)) & 0x20) {
            if (*(unsigned char *)(s1 + 0x1b) & 0x20) {
                FUN_0012fdf0(*(unsigned *)(p + 0xdc), 1);
            } else {
                FUN_0012fdf0(*(unsigned *)(p + 0xdc), 0);
            }
        }
        *(unsigned char *)(s1 + 0x22) = *(unsigned char *)(s1 + 0x1b);
        if (*(unsigned short *)(s1 + 0xe) & 0x40) {
            *(unsigned char *)(s1 + 0x14) += 5;
        } else {
            *(unsigned char *)(s1 + 0x14) += 1;
        }
        if (*(int *)(p + 0x494) & 0x08000000) {
            *(int *)(s1 + 8) |= 0x200000;
        }
      } else {
        *(int *)(s1 + 8) = v & 0xFFDFFFFF;
      }
    }
    w = *(unsigned short *)(s1 + 0xe);
    if ((w & 0xC000) && *(unsigned char *)(s1 + 0x14) >= *(unsigned char *)(s1 + 0x15)) {
        *(unsigned short *)(s1 + 0xe) = w | 0x80;
        if ((*(unsigned short *)(s1 + 0xe) & 0xC000) == 0xC000) {
            *(int *)(s1 + 8) |= 0x880;
        }
    } else {
        *(unsigned short *)(s1 + 0xe) &= 0xFF7F;
    }
    return 0;
}
