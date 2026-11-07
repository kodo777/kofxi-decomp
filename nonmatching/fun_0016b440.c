/* NON-MATCHING best attempt: best 83.2%: target keeps obj+0x314 in s2 (set in first jal delay slot, used for lbu/sb 0x8b after calls); ours folds to 0x39f(s1). Tried plain/uchar ptr, volatile ptr, comma-expr in arg, struct ptr: all folded */
#include "symbols.h"

extern void FUN_00189fe0(int);
extern void FUN_0018a010(int);
extern void FUN_0018d960(int, int, int);
extern void FUN_00141b90(void *);

typedef struct Sub { char pad[0x8b]; unsigned char f; } Sub;

/* FUN_0016b440 0x16B440, 192 bytes */
void FUN_0016b440(char *obj)
{
    Sub *p = (Sub *)(obj + 0x314);
    unsigned short s = *(unsigned short *)(obj + 0xf0);
    unsigned int t;
    FUN_00189fe0(*(int *)(obj + 0xdc));
    FUN_0018a010(*(int *)(obj + 0xdc));
    FUN_0018d960(*(int *)(obj + 0xdc), *(unsigned short *)(obj + 0xea), *(unsigned char *)(obj + 0xf7));
    p->f |= 0x3f;
    *(int *)(obj + 0x270) &= 0x600;
    FUN_00141b90(obj);
    *(unsigned short *)(obj + 0xee) = *(unsigned short *)(obj + 0xec);
    *(unsigned short *)(obj + 0xec) = s;
    *(unsigned short *)(obj + 0xf0) = 0xffff;
    *(unsigned short *)(obj + 0xf2) = 0xffff;
    *(unsigned short *)(obj + 0xf4) = 0xffff;
    *(unsigned int *)(obj + 0x498) |= 0x20;
    t = *(unsigned int *)(obj + 0x490) & ~1;
    *(unsigned int *)(obj + 0x490) = t;
    *(unsigned int *)(obj + 0x490) = t & ~2;
    *(unsigned char *)(obj + 0x3ec) = 0;
}
