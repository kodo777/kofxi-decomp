#include "symbols.h"

extern int FUN_00171ab0(int a);
extern void FUN_0016a220(int a, int b, int c, int d);

/* FUN_0013cee0 0x13CEE0, 80 bytes */
void FUN_0013cee0(unsigned char *a)
{
    if (*(volatile unsigned short *)(a + 0x248) != 0 || *(volatile unsigned short *)(a + 0x24a) != 0) {
        FUN_0016a220(FUN_00171ab0(*(int *)(a + 0xdc)), *(unsigned short *)(a + 0x24a), *(unsigned short *)(a + 0x248), 1);
    }
}
