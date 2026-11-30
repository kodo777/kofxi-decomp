#include "symbols.h"

/* hud_drawEntryPrompts 0x174C70, 128 bytes */
/* desc: Draws the side entry prompts outside the 0x00 scene group, using the in-game variant in group 0x300 and the blinking
 * prompt elsewhere. */
void hud_drawEntryPrompts(int a0, int a1, int s)
{
    if (!(g_9bdae0 & 2)) {
        s = g_sceneId & 0xFF00;
        if (s != 0) {
            if (s != 0x300) {
                if (g_9bda70 & 0x40) {
                    hud_drawStartPrompt(a0, a1, s);
                }
            } else {
                hud_drawGameEntryPrompts(a0, a1, s);
            }
        }
    }
}
