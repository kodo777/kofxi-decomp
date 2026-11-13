/* NON-MATCHING best attempt: best 85.3%: stages 3/4 differ: target keeps p in a2/q in a1/t in a3 and reloads p then q between adds (sum chain s4,s3 accumulators), ours hoists both reloads and picks a3/a2/a1; tried t temp, separate sum vars, signed/unsigned q, decl order */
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
    int sum, s1, s2, s3, s4;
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
    s1 = sum + *p;
    r = FUN_0018dd20(1);
    if (r == 0) return 0;
    p = (unsigned char *)(r + a);
    g_415c80 = *p;
    s2 = s1 + *p;
    r = FUN_0018dd20(2);
    if (r == 0) return 0;
    p = (unsigned char *)(r + e);
    q = (signed char *)p + d * 5;
    t = *p;
    g_415c88 = t;
    g_415c88 = t + *q;
    s3 = s2 + *p;
    s3 += (unsigned char)*q;
    r = FUN_0018dd20(3);
    if (r == 0) return 0;
    p = (unsigned char *)(r + c);
    q = (signed char *)p + d * 4;
    t = *p;
    g_415c90 = t;
    g_415c90 = t + *q;
    s4 = s3 + *p;
    s4 += (unsigned char)*q;
    r = FUN_0018dd20(4);
    if (r == 0) return 0;
    p = (unsigned char *)(r + (g + (h * 3)));
    g_415c98 = *p;
    sum = s4 + *p + f;
    g_415ca0 = f;
    if (sum >= 16) sum = 15;
    return sum;
}
