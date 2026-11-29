/* NON-MATCHING best attempt: best 94.8%: s5/t loop-bound reg coalescing (target reuses each loaded reg for the loop var: x s2->px, y s4->j, t s5->i; ours t->s1 bound) and lw a2/sll before jal menu_queueMessageTile differ (target: lui v0 first, j-andi in v1, move a0 in delay slot); tried temps, int n=t, c=g_1cb0c30, +0; parked retry: i=p[1];n=i (94.1%, reshuffles s2-s5), decl order t,w,h,i,j with i<t direct (94.2%), outer-loop px temp (90.3%); parked phase 2: py=y+(j<<5) temp before call (94.8%, no change), no +0 (94.8%) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_0020c0f0 FUN_0020c0f0_shared_h
#define menu_getMessageImageEntry FUN_00301110_shared_h
#define menu_queueMessageTile FUN_00301130_shared_h
#define menu_flushMessageTiles FUN_003012f0_shared_h
#include "symbols.h"
#undef FUN_0020c0f0
#undef menu_getMessageImageEntry
#undef menu_queueMessageTile
#undef menu_flushMessageTiles

extern short g_3c06c0[][2];
extern short g_3c06c2[][2];
extern int g_1cb0c30;
extern unsigned short *menu_getMessageImageEntry(int);
extern void menu_queueMessageTile(int, int, int);
extern void menu_flushMessageTiles();
extern void FUN_00101150(int, int);
extern void FUN_001017f0(void *, void *);
extern void FUN_0020c0f0();
extern void FUN_0020c110(void *);

/* FUN_003013a0 0x3013A0, 528 bytes */
void FUN_003013a0(int arg)
{
    char buf[96];
    short x = g_3c06c0[arg][0];
    short y = g_3c06c2[arg][0];
    unsigned short *p = menu_getMessageImageEntry(arg & 0xFFFF);
    unsigned short i, j, w, h, t;
    int n, c;
    unsigned short a0 = p[0];
    g_1cb0c30 = 0;
    FUN_0020c110(g_9eb7d8 + ((a0 << 10) + 0x1000));
    w = p[2];
    h = p[3];
    t = p[1];
    FUN_0020c0f0();
    n = t;
    for (i = 0; i < n; i++) {
        for (j = 0; j < w; j++) {
            FUN_00101150(0, 0);
            FUN_001014c8(buf, g_1cb0c30 * 8 + 0x3480, 4, 0x13, 0, 0, 32, 32);
            FUN_0010cee0(0);
            FUN_001017f0(buf, g_9eb7d8 + ((h << 10) + 0x7000));
            FUN_00101150(0, 0);
            menu_queueMessageTile(x + (i << 5), y + (j << 5), g_1cb0c30 + 0);
            g_1cb0c30++;
            if (g_1cb0c30 == 10) {
                menu_flushMessageTiles();
                g_1cb0c30 = 0;
            }
            h++;
        }
    }
    if (g_1cb0c30 != 0) {
        menu_flushMessageTiles();
        g_1cb0c30 = 0;
    }
}
