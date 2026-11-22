/* NON-MATCHING best attempt: best 92.2%: natural g_sides[i].member[g_sides[i].b29].s08 form (all 3 cases) beats the old 89.3% pointer form; remaining: case 0 target CSEs one base (b28 + off, lbu 1/2) and one member base in t0, ours builds separate b29/b2a bases (+12 bytes); cases 1/2 regalloc only (target writes i*0x248 back into a1, ours a3). Tried (&b28)[1]/[2] (same 92.2%), p=&b28 + SideMember *m locals (84.6%) */
#include "symbols.h"
#include "scene.h"

extern int FUN_00143850(char *p, unsigned short v);
extern unsigned short math_compareOp(int a, int b, int c);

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
        r = 0;
        r += g_sides[i].member[g_sides[i].b29].s08;
        r += g_sides[i].member[g_sides[i].b2a].s08;
        break;
    case 1:
        r = g_sides[i].member[g_sides[i].b29].s08;
        break;
    case 2:
        r = g_sides[i].member[g_sides[i].b2a].s08;
        break;
    }
    if (math_compareOp(r, n, x) != 0) {
        FUN_00143850(b, v);
    }
    return 4;
}
