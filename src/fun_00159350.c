#include "symbols.h"

/* fx_cmdSelectScreenPreset 0x159350, 48 bytes */
/* desc: maps command ids 22..24 to presets 0..2 of FUN_00152840 */
int fx_cmdSelectScreenPreset(unsigned char arg0)
{
    FUN_00152840(arg0 - 22);
    return 0;
}
