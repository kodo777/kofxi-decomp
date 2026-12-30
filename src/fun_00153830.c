#include "symbols.h"
int stage_loadBccData(void);

/* stage_loadData 0x153830, 64 bytes */
/* desc: Loads the current stage's data, choosing the loader for ids below 9 or the model-stage loader otherwise. */
int stage_loadData(void)
{
    if (g_stageId < 9) {
        return stage_loadBccData();
    } else {
        return stage_loadModelData();
    }
}
