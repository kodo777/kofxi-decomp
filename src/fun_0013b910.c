#include "symbols.h"

typedef struct Obj13b910 {
    char pad0[0xdc]; int fDC;
    char pad1[0xf7 - 0xe0]; unsigned char fF7;
    char pad2[0x208 - 0xf8]; unsigned char *f208;
    char pad3[0x210 - 0x20c]; unsigned char f210; unsigned char f211;
    char pad4[0x21c - 0x212]; unsigned char f21C;
    char pad5[0x226 - 0x21d]; short f226;
    char pad6[0x238 - 0x228]; unsigned f238; unsigned f23C; short pad240;
    short f242; short f244;
    char pad7[0x248 - 0x246]; short f248; short f24A;
    char pad8[0x25e - 0x24c]; unsigned char f25E;
    char pad9[0x48c - 0x25f]; unsigned f48C; unsigned f490; unsigned f494; unsigned f498;
} Obj13b910;

int side_getPointActor(int);
void com_resetState(Obj13b910 *);
int practice_updateDummy(Obj13b910 *);
int challenge_updateDummy(Obj13b910 *);
unsigned char com_calcAiLevel(Obj13b910 *);
int cam_outcode(Obj13b910 *);
int com_updateSpecialStates(Obj13b910 *);
int com_checkReactions(Obj13b910 *);
int com_getThinkDelay(void);
void com_selectScript(Obj13b910 *);
void com_resetScriptState(Obj13b910 *);
void com_updateSituationFlags(Obj13b910 *);
void com_startScriptOp(int, Obj13b910 *);
int com_checkScriptOpDone(int, Obj13b910 *);
void com_applyInput(Obj13b910 *);

/* com_update 0x13B910, 896 bytes */
/* desc: Per-frame computer-player control: handles reactions, picks and steps a byte script, then applies the virtual input. */
int com_update(Obj13b910 *o)
{
    int a, s;
    if (o == 0) return 0;
    if (!side_getPointActor(o->fDC)) return 0;
    if (o->f498 & 0x40) {
        if (o->f25E != o->fF7) {
            com_resetState(o);
            o->f25E = o->fF7;
        }
    }
    if (!practice_updateDummy(o)) return 0;
    if (!challenge_updateDummy(o)) return 0;
    a = 0;
    o->f242++;
    o->f23C &= ~0x10000;
    g_415cc0 = com_calcAiLevel(o);
    if ((o->f494 & 1) || (o->f48C & 0x2000)) o->f238 |= 0x20;
    if (o->f494 & 1) {
        if (!(o->f23C & 0x40000)) {
            o->f208 = 0;
            o->f23C |= 0x40000;
        }
    } else {
        o->f23C &= ~0x40000;
    }
    if (o->f48C & 0x2000) {
        if (cam_outcode(o)) o->f208 = 0;
    }
    if (com_updateSpecialStates(o)) {
        o->f248 = 0;
        o->f24A = 0;
        return 0;
    }
    if (!(o->f238 & 0x40)) {
        if (com_checkReactions(o)) {
            o->f248 = 0;
            o->f24A = 0;
            return 0;
        }
    }
    if (o->f242 > 0x960) a = 1;
    if (o->f208 == 0) a = 1;
    else if (*o->f208 == 0xff) a = 1;
    if (a) {
        switch (o->f211) {
        case 0: {
            int v = com_getThinkDelay();
            if (v < 0) v = 0;
            o->f210 = v;
            o->f211 = 1;
        }
        case 1:
            if (o->f210) {
                o->f210--;
                return 0;
            }
            o->f211 = 2;
        case 2:
            if (!(o->f490 & 2) || (o->f48C & 0x2000) || (o->f494 & 1) || (o->f494 & 0x200)) {
                com_selectScript(o);
                com_resetScriptState(o);
                break;
            }
            return 0;
        }
    }
    com_updateSituationFlags(o);
    a = 0;
    do {
        s = 0;
        if (a > 10) break;
        {
            int r;
            if (o->f208 == 0) o->f21C = 0xff;
            else o->f21C = *o->f208;
            com_startScriptOp(o->f21C, o);
            r = com_checkScriptOpDone(o->f21C, o);
            if (r) {
                if (o->f208) {
                    o->f208++;
                    a++;
                    if (r == 2) s = 1;
                }
                o->f226 = 0;
                o->f244 = o->f242;
                o->f242 = 0;
            }
        }
    } while (s);
    com_applyInput(o);
    return 0;
}
