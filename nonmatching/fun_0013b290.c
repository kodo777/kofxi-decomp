/* NON-MATCHING best attempt: best 86.9%: loop register allocation differs (target i=a3,q=a2,t=a1, 0xFF in v1, g_9bec80 lhu inside loop, nop after sb); tried volatile cast on g_9bec80, ptr vs index loop, decl order, base-pointer local */
#include "symbols.h"

extern unsigned char g_415bc0[];
extern unsigned char g_415be1[];
extern char s_35c4f0[];
extern char s_35c518[];
extern char s_35c528[];
extern unsigned short s_35c530[];
void FUN_00127120(void *dst, void *src, int n);
void FUN_0013b1f0(void *p, int n);

/* FUN_0013b290 0x13B290, 208 bytes */
void FUN_0013b290(void)
{
    unsigned char *b = g_415bc0;
    unsigned short *t;
    unsigned char *q;
    unsigned int i;

    FUN_00127120(b, s_35c4f0, 33);
    FUN_0013b1f0(b, 33);
    FUN_00127120(g_415be1, s_35c518, 12);
    q = g_415be1 + 5;
    t = s_35c530 + 5;
    for (i = 5; i < 12; i++, q++, t++) {
        if (!(*(volatile unsigned short *)&g_9bec80 & *t)) {
            *q = 0xFF;
        }
    }
    FUN_0013b1f0(b + 33, 12);
    FUN_00127120(b + 45, s_35c528, 2);
}
