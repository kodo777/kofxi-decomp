#include "symbols.h"

extern void FUN_0011ee38(int a, int b, int c, int d, int e);
extern void FUN_0011ed18(int a, int b, int *out);
extern int FUN_00300a60(void);
extern void FUN_003009e0(int a, int b);
extern void FUN_003008e0(int a, void (*cb)(void));
extern void FUN_002fda70(void);

/* fun_00300de0 0x300DE0, 112 bytes */
void FUN_00300de0(void)
{
    int v;

    FUN_0011ee38(0, 0, 0, 0, 0);
    FUN_0011ed18(0, 0, &v);
    if (FUN_00300a60() != 0) {
        FUN_003009e0(14, 1);
        return;
    }
    FUN_003008e0(17, FUN_002fda70);
}
