#include "symbols.h"

typedef struct T158480 {
    short x; short y; char p0[0x88]; unsigned char f8c; char p1[0x4f]; unsigned dc; char p2[0x12];
    unsigned short fF2; char p3[0x4ec]; short f5e0; char p4[6]; void *f5e8;
} T158480;
typedef struct O158480 { char pad[0x10]; T158480 *p; } O158480;
typedef struct A158480 { short a; char pad[6]; short b; char pad2[6]; unsigned char c; } A158480;

extern O158480 *fx_createEffectTask(O158480 *, int, void *, int, int, int);
extern int actor_requestSpriteAnim(unsigned char a, void *b);
extern char D_35E930[];

/* fx_cmdSpawnOptionalEffect 0x158480, 336 bytes */
/* desc: stores a 32-bit code from two halves into the owner's +0x5a0, which FUN_001586b0 later issues */
int fx_cmdSetPendingCode(int a0, O158480 *o, A158480 *a)
{
    ((int *)o->p)[0x5a0 / 4] = (a->a << 16) + a->b;
    return 0;
}
