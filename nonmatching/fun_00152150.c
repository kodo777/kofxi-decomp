/* NON-MATCHING best attempt: best 98.6%: same regalloc diff (ours or/truncate in v1/a0, target v0). Parked retry 2026-11-20 also tried: unsigned short-returning externs (as in src/fun_00142170.c), single-expression b, b|= split (95.5%, drops one andi), separate unsigned short a (94.8%), static inline helper, struct Obj with flags member, int b = (unsigned short)(...): all identical 98.6% or worse */
#include "symbols.h"

typedef struct {
    char pad[0x274];
    unsigned char flags;
} Obj152150;

extern unsigned short stage_outcode(Obj152150 *p);
extern unsigned short cam_outcode(Obj152150 *p);

/* fun_00152150 0x152150, 128 bytes */
void FUN_00152150(Obj152150 *p)
{
    int b = (unsigned short)(stage_outcode(p) | cam_outcode(p));
    if ((b & 0xf0) == 0) {
        p->flags |= 8;
    }
    if ((b & 0xf) == 0) {
        p->flags |= 0x10;
    }
}
