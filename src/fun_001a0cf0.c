#include "symbols.h"

/* side_hideEntryPrompts 0x1A0CF0, 80 bytes */
/* desc: sets the flag that suppresses the entry HUD and, in 0x300-group scenes, sets both sides' bits in g_9bdad8 */
void side_hideEntryPrompts(void)
{
    g_9bdae0 |= 2;
    g_9bdae0 &= 0xFE;
    if ((g_sceneId & 0xFF00) == 0x300) {
        g_9bdad8 |= 3;
    }
}
