/* NON-MATCHING best attempt: split from the 0x158E30 row 2026-11-17 (re-scored after the split); attempt notes of the old row: best 95.3 pct: instruction-identical, only saved-reg allocation differs (target o=s0,s=s1,y=s2,x=s3,r=s4,t reuses s0; ours s=s0,o=s1,r=s2,y=s3,x=s4). Tried decl order, int vs short copies, t scope. Second fn func_00158F60 at 0x158f60 matches 100 pct. */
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
extern int FUN_001563d0(S158e30 *, short *, short *);
extern O158e30 *FUN_00164aa0(O158e30 *, int, void *, int, int, int);
extern void FUN_0015ef60(int, void *);
extern void FUN_0015c820(O158e30 *, int, int);
extern void FUN_0015c600(void);

/* FUN_00158e30 0x158E30 */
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
