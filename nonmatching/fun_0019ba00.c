/* NON-MATCHING best attempt: best 98.5%: sb g_9bd4f8=1 vs sw g_9bd4d8=0 order before jal FUN_00155ca0 (cases 0x41/0x51); retry tried float f0 + 1-arg call (worse), 4f8 before 4d8 after iC, 4f8 first in block (both put lui 4d8 late, worse); call args (arg,0x40800000,t,1) needed for regalloc */
#include "symbols.h"

extern char s_3deef8[], s_3def00[], s_3def28[], s_3def38[];
extern signed char g_9bd570, g_9bd568;
typedef struct { int f0; int i4; char b8; char pad9[3]; int iC; } G500;
#define P530 ((char *)&g_9bd530)
extern int g_9bd4d8, g_9bd4e0, g_9bd4e8, g_9bd4f0, g_9bd520;
extern unsigned char g_9bd578;
extern signed char g_9bd4f8;
extern signed char FUN_0019bf50(char *s, int n);
extern signed char FUN_0019c060(char *p, int a, int b, int c);
extern void FUN_0019f340(char *p);
extern void FUN_0019f310(int a, int b);
extern void pool_freeBlockCoalesce(int p);

/* FUN_0019ba00 0x19BA00, 1040 bytes */
void FUN_0019ba00(void *arg)
{
    unsigned char *st = *(unsigned char **)((char *)arg + 16);
    G500 *g = (G500 *)&g_9bd500;
    signed char r;

    switch (st[1]) {
    case 0:
        if (g_settings.b07 == 0)
            st[1] = 0x20;
        else
            st[1] = 0x30;
        break;
    case 0x20:
        FUN_00197ff0();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x21;
    case 0x21:
        r = FUN_0019bf50(s_3def28, 0);
        g_9bd570 = r;
        if (r == 1) st[1] = 0x22;
        break;
    case 0x22:
        FUN_00197ff0();
        g_9bd568 = 0;
        g_9bd4e8 = 0;
        g_9bd4f0 = 0;
        g_9bd578 = 0;
        st[1] = 0x23;
    case 0x23:
        r = FUN_0019c060(P530, 6, 16, 0);
        g_9bd568 = r;
        if (r == 1) {
            g_9bd520 = g_9bd4e0;
            g_9bd4e0 = 0;
            FUN_0019f340(P530);
            FUN_0019f310(0, 6);
            st[1] = 0x40;
        }
        break;
    case 0x30:
        FUN_00197ff0();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x31;
    case 0x31:
        r = FUN_0019bf50(s_3def38, 0);
        g_9bd570 = r;
        if (r == 1) st[1] = 0x32;
        break;
    case 0x32:
        FUN_00197ff0();
        g_9bd568 = 0;
        g_9bd4e8 = 0;
        g_9bd4f0 = 0;
        g_9bd578 = 0;
        st[1] = 0x33;
    case 0x33:
        r = FUN_0019c060(P530, 6, 16, 0);
        g_9bd568 = r;
        if (r == 1) {
            g_9bd520 = g_9bd4e0;
            g_9bd4e0 = 0;
            pool_freeBlockCoalesce(g_9bd520);
            g_9bd520 = 0;
            FUN_0019f340(P530);
            FUN_0019f310(0, 6);
            st[1] = 0x50;
        }
        break;
    case 0x40:
        FUN_00197ff0();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x41;
    case 0x41:
        r = FUN_0019bf50(s_3def00, 1);
        g_9bd570 = r;
        if (r == 1) {
            int t = g_9bd4d8;
            g->i4 = 1;
            g->f0 = 0x40800000;
            g->iC = t;
            g_9bd4d8 = 0;
            g_9bd4f8 = 1;
            g->b8 = 0;
            FUN_00155ca0(arg, 0x40800000, t, 1);
        }
        break;
    case 0x50:
        FUN_00197ff0();
        g_9bd570 = 0;
        g_9bd4d8 = 0;
        g_9bd4e0 = 0;
        st[1] = 0x51;
    case 0x51:
        r = FUN_0019bf50(s_3deef8, 1);
        g_9bd570 = r;
        if (r == 1) {
            int t = g_9bd4d8;
            g->i4 = 1;
            g->f0 = 0x40800000;
            g->iC = t;
            g_9bd4d8 = 0;
            g_9bd4f8 = 1;
            g->b8 = 0;
            FUN_00155ca0(arg, 0x40800000, t, 1);
        }
        break;
    }
}
