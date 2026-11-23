/* NON-MATCHING best attempt: best 68.4%: still folds 999.0f/255.0f*250.0f. Pass 2 tried file-scope static const floats (63.7%), register float locals (59.8%): both fold. Non-inline static helper ratio(a,b) keeps div.s unfolded but CW emits jal+frame instead of inlining (68.4%, 152 B). g_9cb26b is read with lbu: use *(unsigned char *)&g_9cb26b. Untried: #pragma inline/auto_inline around helper, -O pragma, helper with #pragma always_inline. */
/* NON-MATCHING best attempt (68.4%, but via a real call to ratio(); not the target shape). CW folds 999.0f/255.0f*250.0f
   with literals, locals, register locals, file-scope static const floats, static inline helper. A non-inline static helper
   keeps the constants unfolded but is not auto-inlined (jal + frame). g_9cb26b must be read as unsigned char (target lbu). */
#include "symbols.h"

static float ratio(float a, float b)
{
    return a / b;
}

/* FUN_0014aaf0 0x14AAF0, 144 bytes */
int FUN_0014aaf0(void)
{
    float f = ratio(999.0f, 255.0f) * 250.0f - g_35e0e0[*(unsigned char *)&g_9cb26b & 7];
    if (f < 0.0f) {
        f = 0.0f;
    }
    return f - 999.0f;
}
