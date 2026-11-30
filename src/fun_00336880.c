#include "symbols.h"

extern unsigned short g_9bea26, g_9bea32;
extern void FUN_0014e3f0(int, int);

/* scene_SoundSettingsStepOutput 0x336880, 160 bytes */
/* desc: Sound settings helper that cycles an 8-value option with left/right and plays the cursor sound. */
void scene_SoundSettingsStepOutput(void)
{
    unsigned int f = (unsigned short)(g_9bea26 | g_9bea32);

    int v = g_9cb26b;

    if (f & 0xa0) {
        v = (signed char)(v + 1);
        if (f & 0x80) {
            v = (signed char)(v - 2);
        }
        if ((signed char)v < 0) {
            v = 7;
        } else if ((signed char)v >= 8) {
            v = 0;
        }
        g_9cb26b = v;
        FUN_0014e3f0(0x125, 0);
    }
}
