#include "symbols.h"

extern void FUN_001507a0(void);
extern void FUN_00303670(void);
extern void FUN_00154700(void);
extern void result_resetState(void);
extern void FUN_00175eb0(void);
extern void FUN_00156280(void *scene, int a, int b, int c, int d);
extern void FUN_00193d60(void);
extern void FUN_001738a0(void);
extern void fx_initAll8(void);
extern void FUN_00163c50(void);
extern char scene_TitleMenu[];

/* FUN_0031f300 0x31F300, 144 bytes */
void FUN_0031f300(void)
{
    FUN_001507a0();
    FUN_00303670();
    FUN_00154700();
    result_resetState();
    FUN_00175eb0();
    charRes_resetAll();
    FUN_00156280(scene_TitleMenu, 0, 0, 0, 0);
    task_initPool();
    FUN_00193d60();
    FUN_001738a0();
    fx_initAll8();
    FUN_00163c50();
}
