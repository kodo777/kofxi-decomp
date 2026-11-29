#include "symbols.h"

/* net_setBootDelay 0x351F90, 16 bytes */
/* desc: sets the 30-frame delay used before booting another ELF */
void net_setBootDelay(void)
{
    g_1dfbe90 = 30;
}
