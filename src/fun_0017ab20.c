#include "symbols.h"

/* FUN_0017ab20 0x17AB20, 144 bytes */
int FUN_0017ab20(int a0, char *a1)
{
    signed char *p = (signed char *)g_9bb580;
    int i;

    *(unsigned int *)(a1 + 0xb8) |= 0x80;
    g_9bb580[*(unsigned char *)(a1 + 0x19) * 2] = 0;
    if (*(unsigned char *)(a1 + 0x19) == g_9bb570) {
        g_9bb570--;
        for (i = 0; i < g_9bb570; i++, p += 2) {
            if (!!*p) {
                g_9bb570 = i;
                break;
            }
        }
    }
    return a0 + 2;
}
