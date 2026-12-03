/* NON-MATCHING best attempt: best 99.1%: f < 2u fixed slti->sltiu (98.7->99.1). Only remaining diff: 3-cycle of regs v0/v2/o (ours s4/s7/s0, target s7/s0/s4). Tried (all worse or no change): o declared first assigned later 97.9%, r/one/m declared first 97.2%, v0..v2 as int 96.0%, register on o 99.1% no change. Untested: struct copy of p, reordered tail ifs. Good permuter candidate (pure regalloc). */
#include "symbols.h"

extern char *actor_getOwnerActor(int a);
extern void actor_requestScriptJump(char *a, unsigned short b);

/* FUN_00147c80 0x147c80, 608 bytes */
int FUN_00147c80(unsigned short *p, int b)
{
    unsigned short v0 = p[0];
    unsigned short v1 = p[1];
    unsigned short v2 = p[2];
    unsigned short f = p[3];
    unsigned char r = 0;
    unsigned char one = 0;
    unsigned short m = 0;
    char *o =actor_getOwnerActor(b);

    if (f < 2u) {
        r = 1;
    } else {
        if (f & 1) one = 1;
        if (f & 2) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if (!(actor_getAnimAttrType(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff))
                    m |= 2;
            }
        }
        if (f & 4) {
            if (*(int *)(o + 0x494) & 1) {
                m |= 4;
                r = 1;
            }
        }
        if (f & 8) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if ((actor_getAnimAttrType(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff) == 0x50)
                    m |= 8;
            }
        }
        if (f & 0x10) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if ((actor_getAnimAttrType(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff) == 0x30)
                    m |= 0x10;
            }
        }
        if (f & 0x20) {
            if (!(*(int *)(o + 0x494) & 1)) {
                if ((actor_getAnimAttrType(*(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), *(unsigned short *)(o + 0xec)) & 0xff) == 0x40)
                    m |= 0x20;
            }
        }
        if (one) {
            if ((unsigned short)(m | 1) == f)
                r = 1;
        } else {
            if (m & f)
                r = 1;
        }
    }
    if (r) {
        if (*(int *)(o + 0x490) & 0x2000) {
            actor_requestScriptJump(o, v2);
        } else if (*(int *)(o + 0x48c) & 8) {
            actor_requestScriptJump(o, v1);
        } else {
            actor_requestScriptJump(o, v0);
        }
    }
    return 4;
}
