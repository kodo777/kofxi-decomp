#include "symbols.h"
extern void FUN_00141b90(void *);

extern void FUN_00189fe0(int);
extern char *FUN_0018a010(int a);
extern unsigned *FUN_0018d960(int a, unsigned short b, unsigned char c);

/* FUN_0016b440 0x16B440, 192 bytes */
#pragma push
#pragma opt_propagation off
void FUN_0016b440(char *p)
{
    unsigned id;
    unsigned char *q;
    id = *(unsigned short *)(p + 0xf0);
    q = (unsigned char *)p + 0x314;
    FUN_00189fe0(*(int *)(p + 0xdc));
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
#pragma pop
