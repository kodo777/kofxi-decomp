#include "symbols.h"

/* scene_NameEntryLoop 0x17BFA0, 160 bytes */
/* desc: Per-frame state of scene_NameEntry that waits until no side still has a pending name entry. */
void scene_NameEntryLoop(int p)
{
    int i;
    int cnt;
    int n;

    cnt = 0;
    i = 0;
    n = g_9bdaa0;

    if (n > 0) {
        do {
            if (g_9bda58[i & 0xff] & 3) {
                cnt = (cnt + 1) & 0xff;
            }
            i = (i + 1) & 0xff;
        } while (i < n);
    }
    if (cnt == 0) {
        side_hideEntryPrompts();
        scene_change(scene_NameEntryExit, p);
    }
}
