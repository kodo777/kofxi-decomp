#include "symbols.h"

/* fx_cmdSelectScreenPreset 0x159350, 48 bytes */
/* desc: maps command ids 22..24 to presets 0..2 of stage_startShake */
int fx_cmdSelectScreenPreset(unsigned char arg0)
{
    stage_startShake(arg0 - 22);
    return 0;
}
