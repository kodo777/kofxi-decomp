#include "symbols.h"

/* fun_0013f680 0x13F680, 96 bytes */
/* desc: Looks up a wait count in a data table indexed by two settings clamped to 0-7, used before choosing the next script. */
unsigned char com_getThinkDelay(void)
{
    int a = FUN_0013e170();
    int b = FUN_0013e1a0();
    int p = FUN_0018dd20(5);
    if (p == 0) {
        return 0;
    } else {
        return *(unsigned char *)(p + (a + b * 8));
    }
}
