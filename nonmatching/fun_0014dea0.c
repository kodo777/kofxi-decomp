/* NON-MATCHING best attempt: best 81.5%: target keeps const 10 in v1 and adds after clamp (same pattern as 0x14ddf0); ours folds it. Tried plain expr, int base local, static/inline mk helper (non-inline: 75%), add/clamp nested inlines */
#include "symbols.h"

extern float FUN_0019f230(void);

static inline unsigned char clamp(unsigned char idx)
{
    if (idx >= 2) {
        idx = 0;
    }
    return idx;
}

static inline unsigned char add(unsigned char base, unsigned char idx)
{
    return base + idx;
}

/* FUN_0014dea0 0x14DEA0, 176 bytes */
unsigned int FUN_0014dea0(unsigned int a)
{
    unsigned char r = add(10, clamp((unsigned char)(2.0f * FUN_0019f230())));
    return (a & ~0xFFF) | (r | 0x100);
}
