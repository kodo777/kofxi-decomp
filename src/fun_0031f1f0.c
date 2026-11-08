#include "symbols.h"

extern void FUN_001503a0(void);
extern void FUN_001507a0(void);
extern void FUN_00303670(void);
extern void FUN_001549b0(void);
extern void FUN_00175eb0(void);
extern void FUN_00193d60(void);
extern void FUN_001738a0(void);
extern void FUN_00163c50(void);
extern void FUN_002fff50(void);
extern void FUN_00300450(void);
extern void FUN_003007f0(void);
extern int g_9be470;
extern unsigned char g_9e95b8;
extern char D_3441F0[];

/* FUN_0031f1f0 0x31F1F0, 272 bytes */
void FUN_0031f1f0(void)
{
    FUN_001503a0();
    FUN_001507a0();
    FUN_00303670();
    FUN_001549b0();
    FUN_00154700();
    result_resetState();
    FUN_00175eb0();
    charRes_resetAll();
    if (g_9be470 != 0) {
        g_9bdae0 |= 2;
        FUN_00156350((int)FUN_00300450, (SceneFn)D_3441F0);
    } else {
        g_9e9728 = 1;
        if (g_9e95b8 != 0) {
            FUN_00156350((int)FUN_003007f0, (SceneFn)FUN_002fff00);
        } else {
            FUN_00156350((int)FUN_002fff50, (SceneFn)func_003079C0);
        }
    }
    task_initPool();
    FUN_00193d60();
    FUN_001738a0();
    fx_initAll8();
    FUN_00163c50();
}
