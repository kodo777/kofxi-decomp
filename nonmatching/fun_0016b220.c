/* NON-MATCHING best attempt: best 95.0%: pragma opt_propagation off (optsweep hint) fixes length (92.7->95.0%, 532 bytes both); left: q(p+0x314) and later a share s1 while target puts them in s2 and o1 in s1 (o1/q swap), and in all three actor_getAnimScript/actor_getAnimFrameAttr calls target loads lw a0,0xdc(s4) before lhu a1/lbu a2, ours after (t0/a4 is just naming). Tried: decl order a,b,o2,o1,q (no change 95.0%), q assigned after o1 call (90.5%). Untried: cache p->dc in a local, inline helper for the 3-arg call prefix, permuter (reg-only near miss) */
#include "symbols.h"

extern char *side_getMemberActor(int a);
extern char *side_getPointActor(int a);
extern void actor_getAnimScript(int a, int b, int c);
extern void FUN_00141b90(void *);
extern unsigned char actor_getAnimFrameAttr(int f, int id, int idx, int off, int t);
extern short actor_getAttackParam(unsigned short a, int b, unsigned char c);
extern void side_addI44(int a, int b);
extern void actor_setAnimSubScript(void *, int);

typedef struct { char pad[0x8b]; unsigned char b; } Q;

/* FUN_0016b220 0x16B220, 544 bytes */
#pragma push
#pragma opt_propagation off
void FUN_0016b220(char *p)
{
    int sv =*(unsigned short *)(p + 0xf0);
    char *o1;
    Q *q = (Q *)(p + 0x314);
    char *o2;
    int a, b;
    o1 = side_getMemberActor(*(int *)(p + 0xdc));
    o2 = side_getPointActor(*(int *)(p + 0xdc));
    actor_getAnimScript(*(int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7));
    q->b |= 0x3f;
    *(unsigned int *)(p + 0x270) &= 0x600;
    FUN_00141b90(p);
    *(unsigned short *)(p + 0xee) = *(unsigned short *)(p + 0xec);
    *(unsigned short *)(p + 0xec) = sv;
    *(unsigned short *)(p + 0xf0) = 0xffff;
    *(unsigned short *)(p + 0xf2) = 0xffff;
    *(unsigned short *)(p + 0xf4) = 0xffff;
    *(unsigned int *)(p + 0x498) |= 0x20;
    a = actor_getAnimFrameAttr(*(int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7), *(unsigned short *)(p + 0xec), 1) & 0xff;
    *(short *)(o1 + 0x4da) += actor_getAttackParam(*(unsigned short *)(p + 0xea), a, 10);
    *(short *)(o2 + 0x4da) += actor_getAttackParam(*(unsigned short *)(p + 0xea), a, 12);
    b = actor_getAnimFrameAttr(*(int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7), *(unsigned short *)(p + 0xec), 0) & 0xff;
    *(unsigned int *)(p + 0x49c) &= ~0xc00;
    if (b & 1) *(unsigned int *)(p + 0x49c) |= 0x400;
    if (b & 2) *(unsigned int *)(p + 0x49c) |= 0x800;
    *(unsigned char *)(p + 0x4ea) = (b >> 5) & 7;
    if (b & 8) *(unsigned int *)(p + 0x490) |= 1;
    else *(unsigned int *)(p + 0x490) &= ~1;
    *(unsigned int *)(p + 0x490) |= 2;
    if (*(unsigned int *)(p + 0x4a0) & 0x20) *(unsigned char *)(p + 0x3ec) = *(unsigned char *)(o1 + 0x3ec);
    *(unsigned int *)(p + 0x4a0) &= ~0x20;
    side_addI44((*(unsigned int *)(o1 + 0xdc) & 0xc) >> 2, actor_getAttackParam(*(unsigned short *)(o1 + 0xea), a, 14) * 100);
    actor_setAnimSubScript(p, sv);
}
#pragma pop
