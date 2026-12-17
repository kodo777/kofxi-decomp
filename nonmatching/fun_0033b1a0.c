/* NON-MATCHING best attempt: best 78.6%: register colouring only (target colour order q=s0,c=s1,off=s2,p=s3,side=s4; ours off(CSE temp n100)=s0 first, side s3, q(temp n112) s4) plus case 0/3 scheduling. No effect (byte-identical, 78.6%): side copied to a local declared after q,c,off,p (copy coalesces into the param n32); q removed (already a temp n112); #pragma opt_propagation off. colorsolve wants side coloured before p and n100 (side*0x4b4 CSE) later; untried: permuter on the residue, off not CSE-shared (recompute side*0x4b4 per use / volatile off), opt_common_subs off */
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
extern void FUN_00127120(void *, void *, int);
extern void pause_open(int);

#define B03(i) (*((unsigned char *)&g_sides[0].b03 + (i) * 0x248))
#define M01(i) (*((unsigned char *)&g_sides[0].member[0].m01 + (i) * 0x248 + (B03(i) << 5)))

/* practice_handleSelectButton 0x33B1A0, 832 bytes */
void practice_handleSelectButton(int arg)
{
    char *q;
    unsigned char c;
    int off;
    unsigned short *p;
    int side = arg;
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
                practice_clearInputPlayFlags(3, other);
                c = M01(side);
                off = side * 0x4b4;
                *(&g_9e8b11 + off) = c;
                p = (unsigned short *)(g_9cb290 + side * 0xe612 + c * 0x4b2);
                q = &g_9e8b10 + off;
                FUN_00127120(q + 4, p + 1, 1200);
                *(unsigned short *)((char *)&g_9e8b12 + off) = *p;
                *q = 0;
                *(&g_9e8af0 + side * 12) = 0;
                *(short *)((char *)&g_9e8af2 + side * 12) = 0;
                *(void **)((char *)&g_9e8af4 + side * 12) = p;
                g_9e95c0 = 9;
                g_1dde8c8 = 0;
                g_1dde8b0 = 0;
                g_1dde878 = c;
                pause_open(9);
            } else {
                g_1dde818 = 0;
                g_1dde8f0 = 0;
                g_1dde888 = 0;
            }
            break;
        }
        return;
    } else {
        switch (g_practice.oA) {
        case 0:
            break;
        case 1:
            if (g_9e9738 == 0) {
                g_9bda48 = 0;
                g_1dde7e8 = 0;
                task_create(menu_closeBarsTask, s_404b90, 0, 0, 0);
                g_1dde818 = 8;
                g_1dde810 = 0;
                g_9e9738 = 1;
                FUN_001272d8(&g_1dde868, 0xff, 11);
            }
            break;
        case 2: {
            int v = side ? 2 : 1;
            g_9e95c0 = v;
            pause_open(v);
            break;
        }
        }
    }
}
