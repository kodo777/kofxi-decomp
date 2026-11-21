/* NON-MATCHING best attempt: best 92.7%: retry tried 'register Q *q' declared before o1/o2 (no change, 92.7%), q->f=0x3f as 6-bit bitfield (90.0%, CW emits and/or), real struct P with Q sub at 0x314 and q=&ps->sub (much worse, CW hoists field addresses into regs, uses s0-s8); q=p+0x314 still folds into 0x39f(s4); untried: int off local, q passed to an inline helper */
#include "symbols.h"

extern char *FUN_00189fe0(int a);
extern char *FUN_0018a010(int a);
extern void FUN_0018d960(int a, int b, int c);
extern void FUN_00141b90(void *);
extern unsigned char FUN_0018e180(int f, int id, int idx, int off, int t);
extern short FUN_0018e020(unsigned short a, int b, unsigned char c);
extern void side_addI44(int a, int b);
extern void FUN_001899c0(void *, int);

typedef struct { char pad[0x8b]; unsigned char b; } Q;

/* FUN_0016b220 0x16B220, 544 bytes */
void FUN_0016b220(char *p)
{
    int sv =*(unsigned short *)(p + 0xf0);
    char *o1;
    Q *q = (Q *)(p + 0x314);
    char *o2;
    int a, b;
    o1 = FUN_00189fe0(*(int *)(p + 0xdc));
    o2 = FUN_0018a010(*(int *)(p + 0xdc));
    FUN_0018d960(*(int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7));
    q->b |= 0x3f;
    *(unsigned int *)(p + 0x270) &= 0x600;
    FUN_00141b90(p);
    *(unsigned short *)(p + 0xee) = *(unsigned short *)(p + 0xec);
    *(unsigned short *)(p + 0xec) = sv;
    *(unsigned short *)(p + 0xf0) = 0xffff;
    *(unsigned short *)(p + 0xf2) = 0xffff;
    *(unsigned short *)(p + 0xf4) = 0xffff;
    *(unsigned int *)(p + 0x498) |= 0x20;
    a = FUN_0018e180(*(int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7), *(unsigned short *)(p + 0xec), 1) & 0xff;
    *(short *)(o1 + 0x4da) += FUN_0018e020(*(unsigned short *)(p + 0xea), a, 10);
    *(short *)(o2 + 0x4da) += FUN_0018e020(*(unsigned short *)(p + 0xea), a, 12);
    b = FUN_0018e180(*(int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7), *(unsigned short *)(p + 0xec), 0) & 0xff;
    *(unsigned int *)(p + 0x49c) &= ~0xc00;
    if (b & 1) *(unsigned int *)(p + 0x49c) |= 0x400;
    if (b & 2) *(unsigned int *)(p + 0x49c) |= 0x800;
    *(unsigned char *)(p + 0x4ea) = (b >> 5) & 7;
    if (b & 8) *(unsigned int *)(p + 0x490) |= 1;
    else *(unsigned int *)(p + 0x490) &= ~1;
    *(unsigned int *)(p + 0x490) |= 2;
    if (*(unsigned int *)(p + 0x4a0) & 0x20) *(unsigned char *)(p + 0x3ec) = *(unsigned char *)(o1 + 0x3ec);
    *(unsigned int *)(p + 0x4a0) &= ~0x20;
    side_addI44((*(unsigned int *)(o1 + 0xdc) & 0xc) >> 2, FUN_0018e020(*(unsigned short *)(o1 + 0xea), a, 14) * 100);
    FUN_001899c0(p, sv);
}
