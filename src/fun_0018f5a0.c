#include "symbols.h"

extern void FUN_0018f420(void *);

/* FUN_0018f5a0 0x18F5A0, 80 bytes */
void FUN_0018f5a0(void)
{
    int i;
    int *p = g_9bbb70;
    for (i = 0; i < 32; i++) {
        FUN_0018f420(p);
        p++;
    }
}
