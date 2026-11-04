#include "symbols.h"

extern unsigned char FUN_0013e5e0(void *p);
extern int FUN_001601a0(void *p);
extern char *g_415ca8;

/* FUN_0013e540 0x13E540, 160 bytes */
unsigned char FUN_0013e540(char *a)
{
    int r;
    if (*(unsigned int *)(a + 0x23c) & 0x10) {
        r = ((unsigned char *)g_415ca8)[0x204];
        if (r >= 0x97 && r < 0x99) {
            r = FUN_0013e5e0(a);
        }
    } else {
        r = FUN_0013e5e0(a);
    }
    if (r == 0xF5 && FUN_001601a0(a + 0x268) == 0) {
        r = 0xFF;
    }
    return r;
}
