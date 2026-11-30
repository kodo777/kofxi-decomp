#include "symbols.h"
extern void debug_nameStub(char *s);
extern void file_freeLoadSlots(void);

/* fun_00130770 0x130770, 112 bytes */
/* desc: frees the two ranking resources; called by the ranking exit handler */
void scene_AttractRankingRelease(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        heap_freeAndClear(&g_4155e0[i]);
    }
    debug_nameStub(s_35c428);
    file_freeExtraBlocks();
    file_freeLoadSlots();
}
