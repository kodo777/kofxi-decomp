/* NON-MATCHING best attempt: CW constant-folds 999.0f/255.0f (ours 160 vs 188 bytes); original does runtime div.s of lui-immediates. Tried float literals, float locals, int locals cast to float; same blocker as FUN_0014aaf0 */
#include "symbols.h"

/* FUN_0014ab80 0x14AB80, 192 bytes */
int FUN_0014ab80(unsigned int a)
{
    int mx = 999;
    int d = 255;
    float k = (float)mx / (float)d;
    float f = k * (float)a - (float)g_35e0e0[g_9cb26b & 7];
    if (f < 0.0f) {
        f = 0.0f;
    }
    return (int)(f - (float)mx);
}
