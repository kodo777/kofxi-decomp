#include "symbols.h"
extern void FUN_0019f300(char *s);
extern void file_freeLoadSlots(void);

/* fun_00130770 0x130770, 112 bytes */
/* desc: frees the two ranking resources; called by the ranking exit handler */
void scene_AttractRankingRelease(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        FUN_0018f420(&g_4155e0[i]);
    }
    FUN_0019f300(s_35c428);
    FUN_00322a70();
    file_freeLoadSlots();
}
