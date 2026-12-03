#include "symbols.h"

extern int g_9e97b0;

/* net_showBootMenuPrompt 0x300E50, 96 bytes */
/* desc: State used by net_bootMenuEnter that shows memory card message 0x1f and returns to the main menu when g_9e97b0 is clear,
 * or else shows choice prompt 0x17 whose second option returns to the main menu. */
void net_showBootMenuPrompt(void)
{
    sys_setMemoryLayout(2);
    if (g_9e97b0 == 0) {
        menu_showMcMessage(0x1f, scene_MainMenu_D);
    } else {
        menu_showChoiceDefaultSecond(0x17, 0, (void (*)(void))(int)scene_MainMenu_D);
    }
}
