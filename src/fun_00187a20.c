#include "symbols.h"
#include "challenge.h"

typedef struct CmbEnt { unsigned char pad[0xC]; short v; unsigned char pad2[0x20 - 0xE]; } CmbEnt;
typedef struct CmbSide { unsigned char pad0[0xC]; unsigned int flags; unsigned char pad[0x14C - 0x10]; CmbEnt ent[4]; unsigned char pad2[0x248 - 0x1CC]; } CmbSide;
typedef struct CmbObj {
    unsigned char pad[0xDC]; unsigned int id;
    unsigned char pad1[0x49C - 0xE0]; unsigned int f49c;
    unsigned char pad2[0x4BC - 0x4A0]; short d;
    unsigned char pad3[0x4F0 - 0x4BE]; unsigned char f4f0;
} CmbObj;

#define CS ((CmbSide *)g_sides)

/* actor_applyGaugeS0cDelta 0x187a20, 304 bytes */
/* desc: Applies the pending delta at 0x4bc to member gauge s0c and sets the depleted flags when it drops below zero. */
void actor_applyGaugeS0cDelta(CmbObj *o)
{
    CmbEnt *e = &CS[(o->id & 0xc) >> 2].ent[(o->id & 0x30) >> 4];
    short d = o->d;
    o->d = 0;
    if (!(o->f4f0 & 0x80) && !(g_1d4d918 & 0x10100) && (g_gameMode != 7 || !(g_challenge.flags & 0x1000000)) && d != 0 && !(o->f49c & 0x200)) {
        e->v += d;
        if (e->v < 0) {
            e->v = 0;
            o->f4f0 |= 0x40;
            g_sides[(o->id & 0xc) >> 2].flags0c |= 0x40;
        }
    }
}
