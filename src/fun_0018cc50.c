#include "symbols.h"

extern unsigned char *actor_getCharBattleTable(int a, int b);
extern int actor_runParamLoader(int a, int b, unsigned short x, unsigned short y, int e);
extern short D_364288;
extern short D_36428A;
extern short D_36428C;

/* actor_loadJumpVelocity 0x18CC50, 560 bytes */
/* desc: Loads jump motion values from the character battle table, picking direction by one mode and scaling by another. */
void actor_loadJumpVelocity(unsigned short a, unsigned char m, unsigned char n, Actor *e)
{
    short o[3];
    short def[3];
    short z, y, x;
    short *p;
    float f;
    x = o[0]; y = o[1]; z = o[2];
    def[0] = D_364288;
    def[1] = D_36428A;
    def[2] = D_36428C;
    p = (short *)actor_getCharBattleTable(a, 2);
    if (p == 0) p = def;
    switch (m) {
    case 0: y = p[1]; z = p[2]; x = 0; break;
    case 1: x = p[0]; y = p[1]; z = p[2]; break;
    case 2: x = -p[0]; y = p[1]; z = p[2]; break;
    }
    switch (n) {
    case 0: break;
    case 1: f = y; f *= 0.67f; y = f; break;
    case 2: f = x; f *= 1.5f; x = f; f = y; f *= 0.67f; y = f; break;
    case 3: f = x; f *= 1.6f; x = f; break;
    case 4: break;
    }
    actor_runParamLoader(1, 3, x, 0, (int)e);
    actor_runParamLoader(2, 4, y, z, (int)e);
}
