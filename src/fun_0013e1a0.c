#include "symbols.h"

extern unsigned char g_415c50;

/* com_getSkillStep 0x13E1A0, 48 bytes */
/* desc: Returns the second AI-level index g_415c50, clamped to 7. */
int com_getSkillStep(void)
{
    unsigned char v = g_415c50;
    if (v > 7) {
        v = 7;
        g_415c50 = v;
    }
    return v;
}
