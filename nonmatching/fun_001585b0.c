/* NON-MATCHING best attempt: split from the 0x158480 row 2026-11-17 (re-scored after the split); attempt notes of the old row: best 99.7 pct: only s2/s3 swap left (target x s2, s s3; ours x s3, s s2). id = (k+26)&0xff in cases + FUN_0015ef60(id & 0xff,...) (sibling 0x159C50 pattern) fixed the missing andi a0 and size 304. Declaring s before x (all decls first, loads in asm order) did not change s-regs. Register-only: permuter candidate */
#include "symbols.h"

typedef struct T158480 {
    short x; short y; char p0[0x88]; unsigned char f8c; char p1[0x4f]; unsigned dc; char p2[0x12];
    unsigned short fF2; char p3[0x4ec]; short f5e0; char p4[6]; void *f5e8;
} T158480;
typedef struct O158480 { char pad[0x10]; T158480 *p; } O158480;
typedef struct A158480 { short a; char pad[6]; short b; char pad2[6]; unsigned char c; } A158480;

extern O158480 *FUN_00164aa0(O158480 *, int, void *, int, int, int);
extern void FUN_0015c600(void);
extern int FUN_0015ef60(unsigned char a, void *b);
extern char D_35E930[];

/* FUN_00158480 0x158480, 336 bytes */
int FUN_001585b0(int a0, O158480 *o, A158480 *a)
{
    ((int *)o->p)[0x5a0 / 4] = (a->a << 16) + a->b;
    return 0;
}
