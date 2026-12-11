#include "symbols.h"

extern unsigned short *stage_getScriptSection(int idx);
extern float rand_gameUnitFloat(void);

/* FUN_00153370 0x153370, 176 bytes */
unsigned short FUN_00153370(unsigned short idx)
{
    unsigned short *p = stage_getScriptSection(0);
    unsigned short n = *p++;
    int i;
    int k;
    unsigned short v;

    if (n >= idx) {
        p += idx * 4;
        k = (short)(int)(4.0f * rand_gameUnitFloat());
        for (i = 0; i < 4; i++, k++) {
            v = p[k % 4];
            if (v != 0xffff) {
                break;
            }
        }
        return v;
    }
    return 0;
}
