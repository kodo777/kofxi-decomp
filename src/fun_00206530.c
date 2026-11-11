#include "symbols.h"
#include "menuctx.h"

extern void FUN_00204480(int a0, int a1, char *a2);
extern void FUN_00204f50(int a0);
extern void FUN_00204fa0(int a0);
extern unsigned int g_399820[];
extern unsigned int g_399860[];
extern char s_399efc[];
extern char s_39a064[];
extern struct { unsigned short a, b; } g_39a1d4;

#define B(o) (*((unsigned char *)g_menuCtx + (o)))
#define W(o) (*(int *)((unsigned char *)g_menuCtx + (o)))

/* FUN_00206530 0x206530, 368 bytes */
void FUN_00206530(void)
{
    unsigned int *tbl;
    int x, i;
    unsigned char b, a;
    unsigned short *p;

    if (B(0x4F0) != 0) {
        p = (unsigned short *)&g_39a1d4;
        FUN_00204480(p[0], p[1], s_39a064);
        FUN_00204f50(0);
        if (B(0x4F0) == 2) {
            FUN_00204fa0(W(0x24));
        }
        if (W(0x1C) != 0) {
            b = B(0x66);
            a = B(0x67);
            x = 62;
            tbl = g_399860;
        } else {
            b = B(0x64);
            a = B(0x65);
            x = 336;
            tbl = g_399820;
        }
        if (W(0xC) != 0) {
            for (i = 0; i < 15; i++) {
                FUN_00204480(x, tbl[a], s_399efc);
                x += 16;
            }
        } else if (((unsigned int)g_9bda70 % 30) * 255 / 30 > 136) {
            FUN_00204480(x + b * 16, tbl[a], s_399efc);
        }
    }
}
