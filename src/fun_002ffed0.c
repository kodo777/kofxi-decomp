#include "symbols.h"

/* FUN_002ffed0 0x2FFED0 */
void FUN_002ffed0(void)
{
    FUN_002fdfa0(FUN_002ffee0);
}

/* 0x2FFEE0 */
void FUN_002ffee0(void)
{
    menu_showChoiceDefaultFirst(18, (void (*)(void))(int)FUN_002ff700, (void (*)(void))(int)FUN_002ff940);
}

/* 0x2FFF00 */
void FUN_002fff00(void)
{
    snd_init();
    FUN_001a4610(2);
    g_9e9728 = 1;
    scene_setNext(func_003079C0);
    FUN_002fdfa0(FUN_002fff90);
}
