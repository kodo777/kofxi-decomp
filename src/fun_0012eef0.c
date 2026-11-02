#include "symbols.h"

void FUN_0012e920(void *p);
void FUN_0012ef50(void *p, int b);

/* FUN_0012eef0 0x12EEF0, 96 bytes */
void FUN_0012eef0(char *p)
{
    int i;
    FUN_0012e920(p);
    for (i = 0; i < 3; i++) {
        FUN_0012ef50(p, *(unsigned short *)(p + 0x28c + i * 2));
    }
}
