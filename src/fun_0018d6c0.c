#include "symbols.h"

/* scene_GamePlayBindPackEntry5 0x18D6C0, 48 bytes */
extern int file_getPackEntry(int a, int b);

/* desc: Stores the pointer to entry 5 of pack 5 during gameplay loading. */
int scene_GamePlayBindPackEntry5(void)
{
    g_9bbc00 = file_getPackEntry(5, 5);
    return 1;
}
