#include "symbols.h"

/* menu_setConfirmPadPort 0x343000, 32 bytes */
/* desc: Sets the active pad index g_9e9480 to 0 if pad 1 has button 0x2000 pressed, otherwise 1, recording which pad confirmed. */
void menu_setConfirmPadPort(void)
{
    g_9e9480 = ((g_9bea22 & 0x2000) != 0) ^ 1;
}
