#include "symbols.h"

extern unsigned char g_9b4138;
extern void side_setReady(void);
extern void scene_WinQuoteExit(int);

/* scene_WinQuoteLoop 0x15DBA0, 80 bytes */
/* desc: loop installed by scene_WinQuote_A/B; changes to the exit once g_9b4138 is set */
void scene_WinQuoteLoop(int p)
{
    if (g_9b4138 != 0) {
        side_setReady();
        scene_change(scene_WinQuoteExit, p);
    }
}
