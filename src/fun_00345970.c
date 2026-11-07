#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
extern void FUN_001a48c0(int);
extern void task_setOrCreate(void *, int);
extern void FUN_001a8968(char *);
extern char D_343FF0[];
extern char s_4050a0[];
extern void FUN_003445c0(void);
extern void FUN_00344840(void);
extern void FUN_00345a40(void);
void FUN_002099d0(SceneFn fn);

/* D_345970 0x345970, 208 bytes */
void D_345970(void)
{
    int a;
    int b;
    int c;

    FUN_0011ee38(0, 0, &a, 0, &b);
    FUN_0011ed18(0, 0, &c);
    if (a != 2 || c == -1) {
        FUN_001a48c0(0x39);
        task_setOrCreate(D_343FF0, 1);
        FUN_00156350((int)FUN_003445c0, (SceneFn)FUN_00344840);
    } else {
        FUN_001a48c0(0x32);
        task_setOrCreate(D_343FF0, 1);
        FUN_001a8968(s_4050a0);
        FUN_002099d0((SceneFn)FUN_00345a40);
    }
}
