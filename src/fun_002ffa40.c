#include "symbols.h"

extern void FUN_0011f348(int a, int b);
extern void FUN_0011ed18(int a, int b, int *out);
extern void FUN_002fe060(int a, void (*cb)(void));
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002ffd60(void);
extern void FUN_002ffed0(void);

/* fun_002ffa40 0x2FFA40, 112 bytes */
void FUN_002ffa40(void)
{
    int v;

    FUN_0011f348(0, 0);
    FUN_0011ed18(0, 0, &v);
    if (v == 0) {
        FUN_002fe060(4, FUN_002ffd60);
        return;
    }
    FUN_002fe0d0(22, FUN_002ffed0);
}
