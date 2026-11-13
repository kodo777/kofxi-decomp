#include "symbols.h"

typedef struct { unsigned short x, y; } P2;
extern P2 g_39a1a0, g_39a1a4, g_39a1a8;
extern P2 g_39a1ac, g_39a1b0, g_39a1b4, g_39a1b8, g_39a1bc, g_39a1c0;
extern char s_399c80[];
extern char s_399f74[];
extern void FUN_00204480(int a0, int a1, char *a2);

#define CALL(g, v, s) { P2 *p = (P2 *)&g; FUN_00204480(p->x + (v), p->y, s); }

/* FUN_00204d20 0x204D20, 560 bytes */
void FUN_00204d20(unsigned char a, unsigned char b, unsigned char c)
{
    CALL(g_39a1a0, a * 4, s_399f74);
    CALL(g_39a1a4, b * 4, s_399f74);
    CALL(g_39a1a8, c * 4, s_399f74);
    CALL(g_39a1b8, 0, s_399c80 + (a % 10) * 12);
    CALL(g_39a1ac, 0, s_399c80 + (a / 10) * 12);
    CALL(g_39a1bc, 0, s_399c80 + (b % 10) * 12);
    CALL(g_39a1b0, 0, s_399c80 + (b / 10) * 12);
    CALL(g_39a1c0, 0, s_399c80 + (c % 10) * 12);
    CALL(g_39a1b4, 0, s_399c80 + (c / 10) * 12);
}
