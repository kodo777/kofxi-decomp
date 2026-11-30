#include "symbols.h"

/* sys_getSoftResetPad 0x1A2CA0, 96 bytes */
/* desc: Returns 1 or 2 for the pad holding the soft reset button combination, or 0. */
int sys_getSoftResetPad(void)
{
    if (((short)(g_9bea20 & 0xf09) ^ 0xf09) == 0) {
        return 1;
    }
    if (((short)(g_9bea2c & 0xf09) ^ 0xf09) != 0) {
        return 0;
    }
    return 2;
}
