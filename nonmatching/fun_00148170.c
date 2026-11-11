/* NON-MATCHING best attempt: interrupted run, never verified */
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
    unsigned short v = a[0];
    short n = a[1];
    unsigned short x = a[2];
    unsigned short t = a[3];
    int i = (*(unsigned int *)(b + 0xdc) & 0xc) >> 2;
    int r;
    switch (t) {
    case 2:
        r = MS(B2(i), i);
        break;
    case 1:
        r = MS(B1(i), i);
        break;
    case 0:
        r = 0;
        r += MS(B1(i), i);
        r += MS(B2(i), i);
        break;
    }
    if (math_compareOp(r, n, x) != 0) {
        FUN_00143850(b, v);
    }
    return 4;
}
