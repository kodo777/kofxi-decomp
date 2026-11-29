#include "symbols.h"

typedef struct Obj5C0 {
    char pad0[0x59C];
    unsigned char f59c;
    int f5a0;
    int f5a4;
    unsigned char f5a8;
    char pad5a9[3];
    unsigned short f5ac;
    char pad5ae[0x5B8 - 0x5AE];
    unsigned short f5b8;
    char pad5ba[0x5C4 - 0x5BA];
    unsigned short f5c4;
    char pad5c6[0x5D0 - 0x5C6];
    unsigned short f5d0;
} Obj5C0;

/* actor_resetFxState 0x15C5C0, 64 bytes */
/* desc: actor init helper resetting the +0x59c..+0x5d0 fields later used by the fx commands */
void actor_resetFxState(Obj5C0 *o)
{
    o->f59c &= 0x18;
    o->f5a8 = 0;
    o->f5ac = 0xFF;
    o->f5b8 = 0xFF;
    o->f5c4 = 0xFF;
    o->f5d0 = 0xFF;
    o->f5a0 = -1;
    o->f59c &= 0xFD;
    o->f5a4 = 0;
}
