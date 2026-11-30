#include "symbols.h"
void FUN_00153640(void);

/* stage_loadData 0x153830, 64 bytes */
/* desc: Loads the current stage's data, choosing the loader for ids below 9 or the model-stage loader otherwise. */
void stage_loadData(void)
{
    if (g_stageId < 9) {
        FUN_00153640();
    } else {
        stage_loadModelData();
    }
}
