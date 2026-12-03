#include "symbols.h"

/* save_autoAskDisable 0x2FFED0 */
/* desc: Enters the autosave prompt state that offers to retry card detection or disable autosave. */
void save_autoAskDisable(void)
{
    FUN_002fdfa0(FUN_002ffee0);
}

/* 0x2FFEE0 */
void FUN_002ffee0(void)
{
    menu_showChoiceDefaultFirst(18, (void (*)(void))(int)save_autoDetectCard, (void (*)(void))(int)save_autoDisableExit);
}

/* 0x2FFF00 */
void FUN_002fff00(void)
{
    snd_init();
    sys_setMemoryLayout(2);
    g_9e9728 = 1;
    scene_setNext(func_003079C0);
    FUN_002fdfa0(save_bootDetectCard);
}
