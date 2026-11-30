#include "symbols.h"
#include "challenge.h"
#include "practice.h"

extern short actor_scaleDamage(short a, signed char b);
extern int side_getOpponentIndex(int);

typedef struct DmgEnt { unsigned char pad[8]; short v; short max; unsigned char pad2[0x20 - 0xC]; } DmgEnt;
typedef struct DmgSide { unsigned char pad0[0x14C]; DmgEnt ent[3]; unsigned char pad2[0x248 - 0x1AC]; } DmgSide;
typedef struct DmgObj {
    unsigned char pad[0xDC]; unsigned int id;
    unsigned char pad1[0x4A6 - 0xE0]; short d6; short d8;
    unsigned char pad2[0x4DA - 0x4AA]; short da;
    unsigned char pad3[0x4EB - 0x4DC]; unsigned char b4eb; short s4ec; short s4ee;
    unsigned char f4f0;
} DmgObj;

#define DS ((DmgSide *)g_sides)

/* actor_applyHealthDelta 0x1870E0, 784 bytes */
/* desc: Applies the pending health change at 0x4a8 to the side member's health, clamping it and handling the KO. */
void actor_applyHealthDelta(DmgObj *o)
{
    if (!(o->f4f0 & 0x80)) {
        unsigned int id = o->id;
        short d = o->d8;
        unsigned int side = (id & 0xc) >> 2;
        unsigned int mem = (id & 0x30) >> 4;
        DmgEnt *e = &DS[side].ent[mem];
        o->d8 = 0;
        if (!(g_1d4d918 & 0x10100) && d != 0) {
            if (g_gameMode == 8 && (g_practice.o5 == 0 || g_9e95c0 == 9) && d < 0)
                o->d6 = 180;
            if (g_gameMode == 7) {
                if ((g_challenge.flags & 0x40) && side == (g_9e9720 ^ 1)) {
                    if (d < 0)
                        o->d6 = 180;
                } else if ((g_challenge.flags & 0x80000) && side == g_9e9720 && d < 0)
                    o->d6 = 180;
            }
            {
                short r = actor_scaleDamage(d, side);
                e->v += r;
                if (r > 0 && e->v >= e->max)
                    e->v = e->max;
            }
            if (e->v > 112)
                e->v = 112;
            if (e->v < 0) {
                if (g_gameMode == 8) {
                    if (g_practice.o5 == 0 || g_9e95c0 == 9) { e->v = 0; return; }
                }
                if (g_gameMode == 7) {
                    if ((g_challenge.flags & 0x40) && side == (g_9e9720 ^ 1)) { e->v = 0; return; }
                    if ((g_challenge.flags & 0x80000) && side == g_9e9720) { e->v = 0; return; }
                }
                if (o->b4eb != 0) { e->v = 0; return; }
                e->v = -1;
                o->f4f0 |= 0x80;
                o->da += 112;
                if ((g_9bdb10 & 3) != 3) {
                    side_countKoByType(side_getOpponentIndex(side) & 0xff);
                    side_countMemberKo(side, mem);
                }
            }
            if (o->f4f0 & 0x80) {
                o->s4ec -= 32;
                o->s4ee = maxS16(o->s4ee, 4);
            }
        }
    }
}
