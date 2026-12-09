#include "symbols.h"

/* bullet_scriptFuncNop 0x14A9B0, 16 bytes */
/* desc: Returns 1 and does nothing; it fills all 10 entries of g_fnTable_35e030, the script function table that
 * bullet_callScriptFunc calls. */
int bullet_scriptFuncNop(void)
{
    return 1;
}
