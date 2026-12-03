#include "symbols.h"

extern int g_9e97b0;

/* FUN_00300e50 0x300E50, 96 bytes */
void FUN_00300e50(void)
{
    sys_setMemoryLayout(2);
    if (g_9e97b0 == 0) {
        menu_showMcMessage(0x1f, scene_MainMenu_D);
    } else {
        menu_showChoiceDefaultSecond(0x17, 0, (void (*)(void))(int)scene_MainMenu_D);
    }
}
