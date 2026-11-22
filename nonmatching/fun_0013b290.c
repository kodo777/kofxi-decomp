/* NON-MATCHING best attempt: best 86.9%: loop register allocation differs (target i=a3,q=a2,t=a1; q = (&g_415be1 in v0)+5 not folded, t folded D_35C53A, g_9bec80 lhu + 0xFF after pointer setup, extra nop after sb). Tried: volatile cast, ptr vs index loop, decl order, base-pointer local; retry 3: plain index loop s_35c530[i]/g_415be1[i] (prologue s0 fixed by b=g_415bc0 local), p=g_415be1 then p[i] (85.1%, not strength-reduced: addu), p=g_415be1+5;p++ (86.2%, folded +5). Untried: char/short induction types, 2D/struct view of g_415be1, while/do-while, permuter */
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
