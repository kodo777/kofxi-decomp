#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int *c, int d, int *e);
void FUN_001a48c0(int a);
void task_setOrCreate(void *fn, int a);
extern void D_343FF0(void);
extern void FUN_003445c0(int);
extern void FUN_00344840(int);

/* FUN_00345690 0x345690, 256 bytes */
void FUN_00345690(void)
{
    int b;
    int a;
    int c;
    int i = 0;
    unsigned short v = g_1dfbe90;

    do {
        FUN_0011ee38(0, 0, &b, 0, &a);
        FUN_0011ed18(0, 0, &c);
        switch (c) {
        case -1:
            v = 53;
            break;
        case 0:
        case -2:
            if (b == 2) {
                if (a == 0) {
                    i++;
                    if (i < 5)
                        continue;
                }
                break;
            }
        default:
            v = 37;
            break;
        }
        break;
    } while (1);
    FUN_001a48c0(v);
    task_setOrCreate(D_343FF0, 1);
    FUN_00156350((int)FUN_003445c0, FUN_00344840);
}
