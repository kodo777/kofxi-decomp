#include "symbols.h"

extern short g_3637d8;
extern void *file_createUnpackLzTask(void *packed, int budget, void *pool, void (*done)(void));

/* FUN_001775a0 0x1775A0, 432 bytes */
/* desc: Starts unpacking result slot i (or, for -1, the first loaded slot not yet unpacked) when the unpacker is idle; marks the slot
 * (bit 4) and remembers it in g_3637d8, or clears both when the unpacker cannot start. */
void FUN_001775a0(short i)
{
    int j;
    int n;

    n = g_9baf68->count;
    if (i < -1 || i >= n) {
        return;
    }
    if (file_isUnpackDone()) {
        if (g_3637d8 >= 0) {
            return;
        }
        if (i < 0) {
            for (j = 0; j < n; j++) {
                if (!g_9ba380[j]) {
                    continue;
                }
                if (!g_9bad80[j]) {
                    i = j;
                    break;
                }
            }
            if (i < 0) {
                return;
            }
        }
        if (!g_9ba580[i]) {
            g_9ba580[i] = file_createUnpackLzTask(g_9ba380[i], g_9ba7d8, &g_9bad78, result_onUnpackDone);
            if (g_9ba580[i]) {
                g_9bacf0[i] = 1;
                g_9bac60[i] |= 0x10;
                g_3637d8 = i;
            } else {
                g_9bacf0[i] = 0;
                g_9bac60[i] &= 0xEF;
                g_3637d8 = -1;
            }
        }
    }
}
