#include "symbols.h"

typedef struct S158e30 {
    short f0;
    short f2;
    char pad0[0x8c - 4];
    unsigned char f8c;
    char pad1[0xdc - 0x8d];
    unsigned dc;
    char pad2[0xf2 - 0xe0];
    unsigned short ff2;
    char pad3[0x5e0 - 0xf4];
    short f5e0;
    char pad4[0x5e8 - 0x5e2];
    void *f5e8;
} S158e30;
typedef struct O158e30 { char pad[0x10]; S158e30 *p; } O158e30;
typedef struct A158e30 { short a; char pad[6]; short b; } A158e30;

extern char g_35e968[];
extern int fx_applyFacingOffset(S158e30 *, short *, short *);
extern O158e30 *fx_createEffectTask(O158e30 *, int, void *, int, int, int);
extern void actor_requestSpriteAnim(int, void *);
extern void fx_addFollowObject(O158e30 *, int, int);

/* FUN_00158e30 0x158E30 */

typedef struct S158f60 {
    char pad[0x319];
    unsigned char f319;
    char pad1[9];
    unsigned char f323;
    char pad2[9];
    unsigned char f32d;
    char pad3[9];
    unsigned char f337;
} S158f60;
typedef struct O158f60 { char pad[0x10]; S158f60 *p; } O158f60;

/* FUN_00158f60 0x158F60 */
int FUN_00158f60(int a0, O158f60 *o)
{
    if (o) {
        S158f60 *s = o->p;
        s->f319 |= 8;
        s->f323 |= 8;
        s->f32d |= 8;
        s->f337 |= 8;
    }
    return 0;
}
