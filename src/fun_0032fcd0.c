#include "symbols.h"

typedef struct S32fcd0 {
    char pad0[1];
    char f1;
    short f2;
    short f4;
} S32fcd0;

typedef struct T32fcd0 {
    char pad0[0x10];
    S32fcd0 *f10;
} T32fcd0;

extern void FUN_00301ae0(int, int);
extern void FUN_00301600(int);
extern void FUN_003302f0(void);
extern void FUN_00330970(void);
extern char s_404648[];
extern T32fcd0 *task_create(void (*fn)(void), char *name, int a, int b, int c);

/* fun_0032fcd0 0x32FCD0, 112 bytes */
void FUN_0032fcd0(void)
{
    S32fcd0 *p;
    FUN_00301ae0(0, 0);
    FUN_00301ae0(0, 1);
    FUN_00301600(4);
    FUN_003302f0();
    p = task_create(FUN_00330970, s_404648, 0, 0x34, 0)->f10;
    p->f2 = 0;
    p->f4 = -0x40;
    p->f1 = 0;
}
