/* NON-MATCHING best attempt: best 96.7%: only scheduling of 'sh s2,0x20c' vs 'li v1,-513' at the join differs (target emits li first, sh 20c after); tried if/else orders, early-return else, hoisted s1&~0x200, volatile 0x238 */
#include "symbols.h"

extern int FUN_0013f6e0(void);
extern int FUN_0013d510(int a, int i);
extern void (*g_35dcc0[])(int, void *);

/* FUN_0013f8a0 0x13F8A0, 272 bytes */
void FUN_0013f8a0(char *o)
{
    int i = FUN_0013f6e0();
    unsigned char *p = *(unsigned char **)(o + 0x230);
    int s3 = *(int *)(o + 0x214);
    short s2 = *(short *)(o + 0x20c);
    int s1 = *(volatile int *)(o + 0x238);
    short s0 = *(short *)(o + 0x22a);
    short s6 = *(short *)(o + 0x228);
    int a1, a0;
    *(int *)(o + 0x214) = 1;
    if (i >= 0) {
        g_35dcc0[i](FUN_0013d510(*p, i), o);
        *(int *)(o + 0x214) = s3;
    } else {
        *(int *)(o + 0x214) = s3;
        *(short *)(o + 0x20c) = s2;
        return;
    }
    *(short *)(o + 0x20c) = s2;
    *(short *)(o + 0x22a) = s0;
    *(short *)(o + 0x228) = s6;
    a1 = *(volatile int *)(o + 0x238) & 0x200;
    a0 = a1 | (s1 & ~0x200);
    *(volatile int *)(o + 0x238) = a1;
    *(volatile int *)(o + 0x238) = a0;
    a0 &= ~0x4000;
    *(volatile int *)(o + 0x238) = a0;
    a0 |= 0x80;
    *(volatile int *)(o + 0x238) = a0;
    *(unsigned short *)(o + 0x226) = *(unsigned short *)(o + 0x226) + 1;
}
