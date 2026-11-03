#include "symbols.h"

extern void FUN_0011f348(int a, int b);
extern void FUN_0011ed18(int a, int b, int *out);
extern void FUN_002fe060(int a, void (*cb)(void));
extern void FUN_002fe0d0(int a, void (*cb)(void));
extern void FUN_002ff050(void);
extern void FUN_002fec50(void);

/* fun_002feee0 0x2FEEE0, 112 bytes */
void FUN_002feee0(void)
{
    int v;

    FUN_0011f348(0, 0);
    FUN_0011ed18(0, 0, &v);
    if (v == 0) {
        FUN_002fe060(4, FUN_002ff050);
        return;
    }
    FUN_002fe0d0(22, FUN_002fec50);
}
