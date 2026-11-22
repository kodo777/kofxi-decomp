/* NON-MATCHING best attempt: best 94.6%: size equal, only reg alloc left. Fix that took 85.3->94.6: one sum accumulator (sum += *p; per stage, no s1..s4 chain) and per stage 3/4 't=*p; g=t; sum+=*p; g=t+*q; sum+=(u8)*q;' (reload of p is scheduled before 2nd store). Left: target obj s0/o s5/h s1/g s2/a s4/d s3, f reuses obj's s0, sum reuses o's s5; ours obj s4/o s3/h s0/g s5/a s2/d s1. Stage 3/4: target d*5 in a0, p a2, q a1, t a3; ours v0/a1/a3/a2. Next: separate vars for e6c0 results, decl order, q as r+e+d*5 */
#include "symbols.h"

extern int FUN_0018a010(int);
extern int FUN_0013e170(void);
extern int FUN_0013e1a0(void);
extern int FUN_0013d780(char *);
extern int FUN_0013d7e0(char *);
extern int FUN_0013d860(void);
extern unsigned char FUN_0013e6c0(int);
extern unsigned char FUN_0013e6f0(char *, int);
extern int FUN_0018dd20(int idx);
extern unsigned char g_415c78;
extern unsigned char g_415c80;
extern unsigned char g_415c88;
extern unsigned char g_415c90;
extern unsigned char g_415c98;
extern unsigned char g_415ca0;

int FUN_0013d540(char *obj)
{
    int o = FUN_0018a010(*(int *)(obj + 0xdc));
    int r, a, b, c, d, e, f, g, h;
    unsigned char t;
    signed char *q;
    unsigned char *p;
    int sum;
    if (o == 0) return 0;
    h = (*(unsigned int *)(o + 0xdc) & 0xc) >> 2;
    g = (*(unsigned int *)(obj + 0xdc) & 0xc) >> 2;
    a = FUN_0013e170();
    b = FUN_0013e1a0();
    c = FUN_0013d780(obj);
    d = FUN_0013d7e0(obj);
    e = FUN_0013d860();
    g = FUN_0013e6c0(g);
    h = FUN_0013e6c0(h);
    f = FUN_0013e6f0(obj, o);
    sum = 0;
    r = FUN_0018dd20(0);
    if (r == 0) return 0;
    p = (unsigned char *)(r + (a + b * 8));
    g_415c78 = *p;
    sum += *p;
    r = FUN_0018dd20(1);
    if (r == 0) return 0;
    p = (unsigned char *)(r + a);
    g_415c80 = *p;
    sum += *p;
    r = FUN_0018dd20(2);
    if (r == 0) return 0;
    p = (unsigned char *)(r + e);
    q = (signed char *)p + d * 5;
    t = *p;
    g_415c88 = t;
    sum += *p;
    g_415c88 = t + *q;
    sum += (unsigned char)*q;
    r = FUN_0018dd20(3);
    if (r == 0) return 0;
    p = (unsigned char *)(r + c);
    q = (signed char *)p + d * 4;
    t = *p;
    g_415c90 = t;
    sum += *p;
    g_415c90 = t + *q;
    sum += (unsigned char)*q;
    r = FUN_0018dd20(4);
    if (r == 0) return 0;
    p = (unsigned char *)(r + (g + (h * 3)));
    g_415c98 = *p;
    sum += *p;
    sum += f;
    g_415ca0 = f;
    if (sum >= 16) sum = 15;
    return sum;
}
