#include "symbols.h"

extern int FUN_0013d4c0(int a);
extern int FUN_0013d510(int a, int i);
extern void (*g_35dcc0[])(int, void *);

/* FUN_0013cc90 0x13CC90, 128 bytes */
void FUN_0013cc90(int a, char *b)
{
    int i = FUN_0013d4c0(a);
    int r = FUN_0013d510(a, i);
    if (*(short *)(b + 0x20c) > 0) {
        *(short *)(b + 0x20c) = *(short *)(b + 0x20c) - 1;
    } else {
        *(short *)(b + 0x20c) = 0;
    }
    g_35dcc0[i](r, b);
}
