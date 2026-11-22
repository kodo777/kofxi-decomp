/* NON-MATCHING best attempt: best 88.8%: separate-statement shape (id=lhu 0xf0; uchar *q = p+0x314 as statement; |=/&= on 0x490 as two statements) fixes everything except q: target keeps p+0x314 in s2 (addiu in 1st jal delay slot, lbu/sb 0x8b(s2)), ours folds to 0x39f(s1). Also tried inline helper taking q as arg, do{q=..}while(0): still folded. Matched twin FUN_0016af30 keeps q only because def and use are in different basic blocks (if between); no branch in target here */
#include "symbols.h"

extern void FUN_00189fe0(int);
extern char *FUN_0018a010(int a);
extern unsigned *FUN_0018d960(int a, unsigned short b, unsigned char c);
extern void FUN_00141b90(void *);

/* FUN_0016b440 0x16B440, 192 bytes */
void FUN_0016b440(char *p)
{
    unsigned id;
    unsigned char *q;
    id = *(unsigned short *)(p + 0xf0);
    FUN_00189fe0(*(int *)(p + 0xdc));
    q = (unsigned char *)p + 0x314;
    FUN_0018a010(*(int *)(p + 0xdc));
    FUN_0018d960(*(int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7));
    q[0x8b] |= 0x3f;
    *(int *)(p + 0x270) &= 0x600;
    FUN_00141b90(p);
    *(unsigned short *)(p + 0xee) = *(unsigned short *)(p + 0xec);
    *(unsigned short *)(p + 0xec) = id;
    *(unsigned short *)(p + 0xf0) = 0xffff;
    *(unsigned short *)(p + 0xf2) = 0xffff;
    *(unsigned short *)(p + 0xf4) = 0xffff;
    *(int *)(p + 0x498) |= 0x20;
    *(int *)(p + 0x490) &= ~1;
    *(int *)(p + 0x490) &= ~2;
    *(unsigned char *)(p + 0x3ec) = 0;
}
