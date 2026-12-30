/* The unfolded -4.0f + 20.0f comes from a function-scope local `base = -4.0f` and a separate `y += 20.0f` statement. */
#include "symbols.h"
extern void hud_stepContinueCountdown(int, float, float);

extern float g_363730[];
extern float g_363740[];
extern int g_363750[];
extern char s_366150[];
extern char s_366148[];
extern void hud_stepEntryCountdown(int, float, float);

/* desc: Draws each side's in-game entry prompt and runs its countdown according to the side entry bits. */
void hud_drawGameEntryPrompts()
{
    int i;
    float x, y;
    float base = -4.0f;

    for (i = 0; i < g_9bdaa0; i++) {
        int bit = 1 << i;
        if (g_9bdad8 & bit) {
            if (!(g_9bdb10 & bit)) {
                if (!(g_9bda70 & 0x40)) {
                    return;
                }
                x = g_363730[i * 2];
                y = g_363730[i * 2 + 1];
                y += 20.0f;
                gfx_drawString(s_366150, g_9bd538, x, y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
        } else if (g_363750[g_9bdab8[i]] != 255) {
            if (g_9bdaf0 == 0 && (g_9bda70 & 0x40)) {
                x = g_363740[i];
                y = base;
                y += 20.0f;
                gfx_drawString(s_366148, g_9bd538, x - 28.0f, y, 0, 1, 17.0f, 512.0f, -1, 0);
            }
            if (g_9bdaf0 & bit) {
                hud_stepContinueCountdown(i, x, y);
            } else if (g_9bdaf0 & (bit * 4)) {
                hud_stepEntryCountdown(i, x, y);
            }
        }
    }
}
