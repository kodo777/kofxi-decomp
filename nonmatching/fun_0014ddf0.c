/* NON-MATCHING best attempt: best 85.9%: target keeps const 1 in a1 and adds after (u8)(v*2) (likely inlined helper with base arg); ours folds it. Tried plain expr, uchar/int local 'one', static inline mk/clamp helpers, ternary clamp. */
#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0014ddf0 0x14DDF0, 176 bytes */
unsigned int FUN_0014ddf0(unsigned int a)
{
    unsigned char v = (unsigned char)(4.0f * FUN_0019f230());
    if (v >= 4) {
        v = 0;
    }
    return (a & ~0xFFF) | ((unsigned char)(1 + (unsigned char)(v * 2)) | 0x100);
}
