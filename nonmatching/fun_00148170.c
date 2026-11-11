/* NON-MATCHING best attempt: best 89.3%: only regalloc differs in the i*0x248 chain (target keeps offset in a1/t0, ours a3/a4) and byte/member addu dest regs; load order i,t,v,n,x and case 0,1,2 order fixed; case 0 via p=&b28 + p[1],p[2] shared; i*=0x248 / o temp / Side* all give same or worse */
#include "symbols.h"
#include "scene.h"

extern int FUN_00143850(char *p, unsigned short v);
extern unsigned short math_compareOp(int a, int b, int c);

#define B1(i) (*((unsigned char *)((char *)&g_sides[0].b29 + (i) * 0x248)))
#define B2(i) (*((unsigned char *)((char *)&g_sides[0].b2a + (i) * 0x248)))
#define MS(k, i) (*(short *)((char *)&g_sides[0].member[0].s08 + (i) * 0x248 + (k) * 0x20))

/* FUN_00148170 0x148170, 368 bytes */
int FUN_00148170(unsigned short *a, char *b)
{
    int i = (*(unsigned int *)(b + 0xdc) & 0xc) >> 2;
    unsigned short t = a[3];
    unsigned short v = a[0];
    short n = a[1];
    unsigned short x = a[2];
    int r;
    switch (t) {
    case 0:
        {
            unsigned char *p;
            char *m;
            i *= 0x248;
            p = (unsigned char *)((char *)&g_sides[0].b28 + i);
            m = (char *)&g_sides[0].member[0].s08 + i;
            r = 0;
            r += *(short *)(m + p[1] * 0x20);
            r += *(short *)(m + p[2] * 0x20);
        }
        break;
    case 1:
        {
            unsigned char *p;
            char *m;
            i *= 0x248;
            p = (unsigned char *)&g_sides[0].b29 + i;
            m = (char *)&g_sides[0].member[0].s08 + i;
            r = *(short *)(*p * 0x20 + m);
        }
        break;
    case 2:
        {
            unsigned char *p;
            char *m;
            i *= 0x248;
            p = (unsigned char *)&g_sides[0].b2a + i;
            m = (char *)&g_sides[0].member[0].s08 + i;
            r = *(short *)(*p * 0x20 + m);
        }
        break;
    }
    if (math_compareOp(r, n, x) != 0) {
        FUN_00143850(b, v);
    }
    return 4;
}
