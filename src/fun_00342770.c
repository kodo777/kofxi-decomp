#include "symbols.h"

extern unsigned char g_9bda50;
extern signed char g_9bdc9d[];

/* FUN_00342770 0x342770, 144 bytes */
void FUN_00342770(void)
{
    signed char v;

    if (g_gameMode == 6) {
        v = g_9bdc9d[(g_9bda50 ^ 1) * 0x248];
        if (v < 40) {
            if (g_9bec90[v] != 0xFF) {
                g_9bec90[v] = 0xFF;
                g_9e9718 |= 0x4000;
            }
        }
    }
}
