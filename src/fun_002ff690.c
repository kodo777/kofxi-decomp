#include "symbols.h"
extern void FUN_002fd030(void);
extern void FUN_002fda10(void);

extern unsigned char g_9cb288;
extern unsigned char g_1cb0c28;
extern void FUN_002099d0(void (*fn)(void));
extern void save_autoDetectCard(void);

/* save_startAutoSaveFlow 0x2FF690, 112 bytes */
/* desc: Entry of the autosave flow: leaves at once if autosave is off, otherwise sets up memory and fade and enters the card
 * check. */
void save_startAutoSaveFlow(void)
{
    if (g_9cb288 == 0) {
        FUN_002099d0(FUN_002fda10);
    } else {
        sys_setMemoryLayout(2);
        g_9e9728 = 1;
        g_1cb0c28 = 0;
        FUN_002fd030();
        FUN_002fdfa0(save_autoDetectCard);
    }
}
