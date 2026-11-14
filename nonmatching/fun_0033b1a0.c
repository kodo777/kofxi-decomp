/* NON-MATCHING best attempt: best 75.1%: structure matches (switch/else tree, all stores); differs in s3 vs s4 for side in the prologue, order of the g_sides+0x3/0x14d address math in case 0/3 (M01/B03 offset macros, other=!(side!=0), return vs break tried) */
#include "symbols.h"
#include "../include/scene.h"
#include "../include/practice.h"

extern unsigned char g_9e8b11;
extern unsigned short g_9e8b12;
extern short g_9e8af2;
extern void *g_9e8af4;
extern unsigned char g_9cb290[];
extern int g_1dde8b8;
extern unsigned char g_1dde878;
extern int g_1dde8b0;
extern unsigned char g_1dde888;
extern int g_9bda48;
extern char s_404b90[];
extern void FUN_0032fe70(void);
extern void task_create(void (*)(void), char *, int, int, int);
extern void FUN_00127120(void *, void *, int);
extern void FUN_003054d0(int);

#define B03(i) (*((unsigned char *)&g_sides[0].b03 + (i) * 0x248))
#define M01(i) (*((unsigned char *)&g_sides[0].member[0].m01 + (i) * 0x248 + (B03(i) << 5)))

/* FUN_0033b1a0 0x33B1A0, 832 bytes */
void FUN_0033b1a0(int side)
{
    int other = !(side != 0);
    if (g_9e95c0 == 9) {
        switch (g_1dde8b8) {
        case 0:
            if (g_9e9738 == 0) {
                if (*(unsigned char *)(&g_9e8b10 + other * 0x4b4) == 0) {
                    (&g_9e8b10)[side * 0x4b4] = 1;
                    *(unsigned short *)((char *)&g_9e8b12 + side * 0x4b4) = 0;
                    *(&g_9e8b11 + side * 0x4b4) = M01(side);
                }
                g_1dde818 = 0;
                return;
            }
            return;
        case 3:
            if (g_9bd590 == 0) {
                unsigned char c;
                unsigned short *p;
                char *q;
                FUN_0033ba10(3, other);
                c = M01(side);
                *(&g_9e8b11 + side * 0x4b4) = c;
                p = (unsigned short *)(g_9cb290 + side * 0xe612 + c * 0x4b2);
                q = &g_9e8b10 + side * 0x4b4;
                FUN_00127120(q + 4, p + 1, 1200);
                *(unsigned short *)((char *)&g_9e8b12 + side * 0x4b4) = *p;
                *q = 0;
                *(&g_9e8af0 + side * 12) = 0;
                *(short *)((char *)&g_9e8af2 + side * 12) = 0;
                *(void **)((char *)&g_9e8af4 + side * 12) = p;
                g_9e95c0 = 9;
                g_1dde8c8 = 0;
                g_1dde8b0 = 0;
                g_1dde878 = c;
                FUN_003054d0(9);
            } else {
                g_1dde818 = 0;
                g_1dde8f0 = 0;
                g_1dde888 = 0;
            }
            break;
        }
    } else {
        switch (g_practice.oA) {
        case 1:
            if (g_9e9738 == 0) {
                g_9bda48 = 0;
                g_1dde7e8 = 0;
                task_create(FUN_0032fe70, s_404b90, 0, 0, 0);
                g_1dde818 = 8;
                g_1dde810 = 0;
                g_9e9738 = 1;
                FUN_001272d8(&g_1dde868, 0xff, 11);
            }
            break;
        case 2:
            g_9e95c0 = side ? 2 : 1;
            FUN_003054d0(g_9e95c0);
            break;
        }
    }
}
