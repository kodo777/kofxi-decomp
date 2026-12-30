#include "symbols.h"
#include "port.h"

/* pad_getCoinEventStub 0x19F710, 16 bytes */
/* desc: Empty stub whose result hud_updateEntryAndCredits reads as an event code, playing a sound effect when it is 1 or 2. */
int pad_getCoinEventStub(void)
{
    /* the PS2 returns whatever v0 holds: at its one caller (hud_updateEntryAndCredits) that is a lui result, low byte 0 */
    PORT_RETURN(0)
}
