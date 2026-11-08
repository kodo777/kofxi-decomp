#include "symbols.h"

typedef struct TData { int p0, p4, p8, pC, p10, p14; } TData;
typedef struct TRec { char pad[0x10]; TData *data; } TRec;

extern void FUN_001a4b00(void);
extern void FUN_0032c7d0(void);
extern void FUN_00301ae0(int, int);
extern void FUN_0033f2c0(void);
extern void FUN_00331180(void);
extern void FUN_0032fcd0(void);
extern void task_initPool(void);
extern TRec *task_create(void (*fn)(void), char *name, int a, int b, int c);
extern int FUN_00156280(void (*fn)(void), int b, int c, int d, int e);
extern char s_404f08[];

/* FUN_00342680 0x342680, 240 bytes */
void FUN_00342680(void)
{
    TData *d;
    FUN_001a4b00();
    FUN_0032c7d0();
    FUN_00301ae0(0, 6);
    FUN_00301ae0(2, 12);
    FUN_00156280(FUN_0033f2c0, 0, 0, 0, 0);
    task_initPool();
    g_1dde7e8 = 255;
    g_1ddea60 = 1;
    g_1dde820 = 17;
    d = task_create(FUN_00331180, s_404f08, 0, 52, 0)->data;
    d->p8 = g_1ddea78;
    d->p10 = 90;
    d->pC = 1;
    d->p10 = 0;
    d->p14 = 0;
    g_1dde818 = 0;
    FUN_0032fcd0();
    g_9bdae0 |= 2;
}
