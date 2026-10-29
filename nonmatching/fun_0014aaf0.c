/* NON-MATCHING best attempt: CW constant-folds 999.0f/255.0f*250.0f (ours 108 vs 140 bytes); original keeps div.s of lui-immediates. Tried literals, locals, static inline helper, int casts; none stop the fold. */
#include "symbols.h"

/* FUN_0014aaf0 0x14AAF0, 144 bytes */
int FUN_0014aaf0(void)
{
    float f = (float)999 / (float)255 * 250.0f - (float)g_35e0e0[g_9cb26b & 7];
    if (f < 0.0f) {
        f = 0.0f;
    }
    return (int)(f - 999.0f);
}
