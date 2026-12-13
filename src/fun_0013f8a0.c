#include "symbols.h"

extern int com_findNextActionOp(void *o);
extern int com_getScriptOpIndex(int a, int i);
extern void (*g_comOpStart[])(int, void *);

/* Members of the object used here; offsets 0x20C and 0x214 agree with Actor in include/actor.h. */
typedef struct Obj13f8a0 {
    char           pad000[0x20c];
    short          s20c;
    char           pad20e[0x214 - 0x20e];
    int            i214;
    char           pad218[0x226 - 0x218];
    unsigned short h226;
    short          s228;
    short          s22a;
    char           pad22c[0x230 - 0x22c];
    unsigned char *p230;
    char           pad234[0x238 - 0x234];
    int            flags238;
} Obj13f8a0;

/* com_prestartNextAction 0x13F8A0, 272 bytes */
/* desc: Runs the setup handler of the next action opcode early while preserving the current op's timers and flags. */
void com_prestartNextAction(Obj13f8a0 *o)
{
    int i = com_findNextActionOp(o);
    unsigned char *p = o->p230;
    int s3 = o->i214;
    short s2 = o->s20c;
    int s1 = o->flags238;
    short s0 = o->s22a;
    short s6 = o->s228;
    o->i214 = 1;
    if (i >= 0) {
        g_comOpStart[i](com_getScriptOpIndex(*p, i), o);
    } else {
        o->i214 = s3;
        o->s20c = s2;
        return;
    }
    o->i214 = s3;
    o->s20c = s2;
    o->s22a = s0;
    o->s228 = s6;
    o->flags238 &= 0x200;
    o->flags238 |= s1 & ~0x200;
    o->flags238 &= ~0x4000;
    o->flags238 |= 0x80;
    o->h226 = o->h226 + 1;
}
