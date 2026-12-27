#include "symbols.h"
#include "port.h"

typedef struct Obj {
    char pad0[0x1c];
    int f1c;
    char pad20[0x214];
    unsigned short f234;
    int f238;
    char pad23c[0x45];
    unsigned char f281;
    unsigned char f282;
    char pad283[0x20d];
    int f490;
} Obj;

/* com_checkActorStateCond 0x13F450, 432 bytes */
/* desc: Script condition testing one of several state flags of the computer's own actor. */
int com_checkActorStateCond(unsigned int a0, Obj *o)
{
    switch (a0) {
    case 0:
        if (o->f490 & 0x2000) { o->f238 |= 0x100; return 1; }
        break;
    case 1:
        if (!(o->f490 & 2)) { o->f238 |= 0x100; return 1; }
        break;
    case 2:
        if (o->f282) { o->f238 |= 0x100; return 1; }
        break;
    case 3:
        if (o->f281 & 0x10) { o->f238 |= 0x100; return 1; }
        break;
    case 4:
        if (o->f1c < 0) { o->f238 |= 0x100; return 1; }
        break;
    case 5:
        if (!(o->f490 & 0x2000)) { o->f238 |= 0x100; return 1; }
        break;
    }
    o->f238 &= ~0x100;
    return 0;
}

/* desc: Script-condition style handler that sets or clears bit 0x100 of field 0x234 according to bit 0x20000 of field 0x238 and
 * the case argument. */
int com_checkScriptFlagToggle(int a0, Obj *o)
{
    /* a0 other than 0 or 1 leaves r unset. The PS2 returns the v0 its caller left: both callers dispatch through the table
       at 0x35DD60 with jalr v0 (0x13F7AC, 0x141940), so v0 is this function's own address, 0x13F570. 0x13F7B4 tests it for
       nonzero (the script advances); 0x141940 ignores it. */
    int r PORT_UNINIT(0x13F570);
    switch (a0) {
    case 0:
        if (o->f238 & 0x20000) { o->f234 &= 0xfeff; r = 1; }
        else { o->f234 |= 0x100; r = 0; }
        break;
    case 1:
        if (o->f238 & 0x20000) { o->f234 |= 0x100; r = 0; }
        else { o->f234 &= 0xfeff; r = 0; }
        break;
    }
    return r;
}
