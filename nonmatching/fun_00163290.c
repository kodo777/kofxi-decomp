/* NON-MATCHING best attempt: best 82.5%: target spills short args dx/dy to stack (sh a2,0xae(sp); sh a3,0xac(sp)) with b in s8 and slot*4 in s7; ours keeps them in s7/s8. six wants daddiu s6,zero,1 (long/ushort/int all failed). g_sides+0x90 base is lui/addiu once in target, ours folds %lo. Tried: K&R, unprototyped task_create, volatile &dx, base-pointer form. */
#include "symbols.h"

typedef struct O163290 { char pad[0x10]; char *p; } O163290;
extern O163290 *task_create();
extern short FUN_00162ff0(unsigned);
extern int FUN_00163080(unsigned);
extern unsigned char *FUN_00189ef0(int);
extern void FUN_00163500(O163290 *, void *);
extern void FUN_00155ca0(void *);
extern void FUN_00141cf0();
extern void FUN_001637f0();
extern void FUN_00163940();
extern int g_361ef0[];
extern int g_361f00[];
extern char s_3dd428[];
extern char s_3dd438[];

/* FUN_00163290 0x163290, 624 bytes */
O163290 *FUN_00163290(O163290 *arg, int b, short dx, short dy)
{
    long six = 0;
    char *pd = arg->p;
    unsigned char side = (*(unsigned *)(pd + 0xdc) & 0xc) >> 2;
    O163290 *t1, *t2;
    char *d1, *d2;
    int slot;
    unsigned char *q;

    if (FUN_00162ff0(*(unsigned *)(pd + 0xdc)) == 0)
        return 0;
    q = FUN_00189ef0((*(unsigned *)(pd + 0xdc) & 0xc) >> 2);
    if (q != 0 && q[((*(unsigned *)(pd + 0xdc) & 0x30) >> 4) + 4] == 5)
        six = 1;
    if (six != 0)
        t1 = task_create(FUN_00163940, s_3dd428, g_361ef0[side], 0x60c, arg);
    else
        t1 = task_create(FUN_001637f0, s_3dd428, g_361ef0[side], 0x60c, arg);
    if (t1 == 0)
        return 0;
    slot = FUN_00163080(*(unsigned *)(pd + 0xdc));
    *(O163290 **)((char *)&g_sides[side] + 0x90 + slot * 4) = t1;
    d1 = t1->p;
    *(unsigned *)(d1 + 0xdc) = *(unsigned char *)(pd + 0xdc) | 0x8000;
    *(unsigned char *)(d1 + 0x5f1) = slot;
    t2 = task_create(FUN_00141cf0, s_3dd438, g_361f00[side], 0x60c, arg);
    if (t2 == 0) {
        FUN_00155ca0(t1);
        return 0;
    }
    *(O163290 **)((char *)&g_sides[side] + 0xa8 + slot * 4) = t2;
    d2 = t2->p;
    *(O163290 **)(d2 + 0x5dc) = t2;
    *(short *)(d2 + 0xea) = b & 0xff;
    *(unsigned char *)(d2 + 0x5f1) = slot;
    FUN_00163500(t2, arg);
    if (six == 0)
        *(short *)(d2 + 0xf2) = 0;
    else
        *(short *)(d2 + 0xf2) = 0xb;
    *(short *)d2 = *(short *)d2 + dx;
    *(short *)(d2 + 2) = *(short *)(d2 + 2) + dy;
    return t2;
}
