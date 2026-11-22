/* NON-MATCHING best attempt: best 90.8%: (82.5->90.8) strided-field stores ((O**)((char*)&g_sides[0].pad84[0xc] + i*0x248))[slot] keep the g_sides+0x90 base in a reg like target, and an int i = side assigned inside each six arm makes dx/dy spill to stack (prologue now matches). Left: s2/s3 swapped for i vs i*4; second task_create arg scheduling (g_361f00 addiu/a3/t0 order); final if/else wants beqzl (try swapping arms: six!=0 -> 0xb first); six still addiu not daddiu (long, long long, ushort, int all fail). */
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
    long long six = 0;
    char *pd = arg->p;
    unsigned char side = (*(unsigned *)(pd + 0xdc) & 0xc) >> 2;
    O163290 *t1, *t2;
    char *d1, *d2;
    int slot;
    int i;
    unsigned char *q;

    if (FUN_00162ff0(*(unsigned *)(pd + 0xdc)) == 0)
        return 0;
    q = FUN_00189ef0((*(unsigned *)(pd + 0xdc) & 0xc) >> 2);
    if (q != 0 && q[((*(unsigned *)(pd + 0xdc) & 0x30) >> 4) + 4] == 5)
        six = 1;
    if (six != 0) {
        i = side;
        t1 = task_create(FUN_00163940, s_3dd428, g_361ef0[i], 0x60c, arg);
    } else {
        i = side;
        t1 = task_create(FUN_001637f0, s_3dd428, g_361ef0[i], 0x60c, arg);
    }
    if (t1 == 0)
        return 0;
    slot = FUN_00163080(*(unsigned *)(pd + 0xdc));
    ((O163290 **)((char *)&g_sides[0].pad84[0xc] + i * 0x248))[slot] = t1;
    d1 = t1->p;
    *(unsigned *)(d1 + 0xdc) = *(unsigned char *)(pd + 0xdc) | 0x8000;
    *(unsigned char *)(d1 + 0x5f1) = slot;
    t2 = task_create(FUN_00141cf0, s_3dd438, g_361f00[i], 0x60c, arg);
    if (t2 == 0) {
        FUN_00155ca0(t1);
        return 0;
    }
    ((O163290 **)((char *)g_sides[0].wa8 + i * 0x248))[slot] = t2;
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
