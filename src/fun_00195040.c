#include "symbols.h"

extern unsigned short g_9bd0e0;
extern int g_9bd0f0;
extern unsigned char *actor_getCharHitTable(unsigned short a, unsigned char b);
extern unsigned char D_365BC0[];
extern int (*D_365EA0[])(int, int, int);

/* desc: Box check handler that remaps a character-specific kind through the character table and dispatches to that defense
 * handler. */
short actor_boxCheckRemapKind(int a, int b, int c)
{
    return D_365EA0[D_365BC0[(unsigned char)(actor_getCharHitTable(g_9bd0e0, 2)[(unsigned char)((c & 0xff) - 0x70)] + 0x80)]](a, b, c);
}

int func_001950E0(int a, unsigned char b)
{
    if ((unsigned char)(b - 15) < 13) {
        if (g_9bd0f0 & 0x600c00) return 0;
    }
    return -1;
}

int func_00195130(int a, unsigned char b)
{
    return -(short)((unsigned char)(b - 15) >= 13);
}

int func_00195160(int a, unsigned char b)
{
    return -(short)((unsigned char)(b - 15) >= 13);
}

#define FSTUB(n) int func_##n(void) { return -1; }
FSTUB(00195190) FSTUB(001951A0) FSTUB(001951B0) FSTUB(001951C0)
FSTUB(001951D0) FSTUB(001951E0) FSTUB(001951F0) FSTUB(00195200)
FSTUB(00195210) FSTUB(00195220) FSTUB(00195230) FSTUB(00195240)
FSTUB(00195250) FSTUB(00195260) FSTUB(00195270) FSTUB(00195280)
FSTUB(00195290) FSTUB(001952A0) FSTUB(001952B0) FSTUB(001952C0)
FSTUB(001952D0) FSTUB(001952E0) FSTUB(001952F0) FSTUB(00195300)
FSTUB(00195310) FSTUB(00195320) FSTUB(00195330) FSTUB(00195340)
FSTUB(00195350) FSTUB(00195360) FSTUB(00195370) FSTUB(00195380)
FSTUB(00195390) FSTUB(001953A0) FSTUB(001953B0) FSTUB(001953C0)
FSTUB(001953D0) FSTUB(001953E0) FSTUB(001953F0) FSTUB(00195400)
FSTUB(00195410) FSTUB(00195420) FSTUB(00195430) FSTUB(00195440)
FSTUB(00195450) FSTUB(00195460) FSTUB(00195470) FSTUB(00195480)
FSTUB(00195490) FSTUB(001954A0) FSTUB(001954B0) FSTUB(001954C0)
FSTUB(001954D0) FSTUB(001954E0) FSTUB(001954F0) FSTUB(00195500)
FSTUB(00195510) FSTUB(00195520) FSTUB(00195530) FSTUB(00195540)
