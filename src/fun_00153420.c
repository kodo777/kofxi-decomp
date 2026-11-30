#include "symbols.h"

/* stage_getObjectScriptDataId 0x153420, 80 bytes */
extern unsigned short *stage_getScriptSection(int idx);

/* desc: Looks up entry idx in section 1 of the stage script table block, giving the value passed to obj_scriptGetData, or -1 if
 * out of range. */
int stage_getObjectScriptDataId(int idx)
{
    unsigned short *p = stage_getScriptSection(1);
    unsigned short i = idx;
    if (*p >= i) {
        return p[i + 1];
    }
    return -1;
}
