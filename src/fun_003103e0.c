#include "symbols.h"

extern int g_9bda38;
extern int g_9bda40;
extern volatile char g_9b4820;
extern void FUN_0012f960(void);
extern void FUN_0017db00(int);
extern void FUN_003112f0(void);
extern void FUN_0016a8b0(unsigned char, int);
extern int FUN_00353f20(int);
extern void FUN_003106e0(int);

/* FUN_003103e0 0x3103E0, 304 bytes */
void FUN_003103e0(int arg)
{
    FUN_0012f960();
    FUN_0017db00(arg);
    FUN_003112f0();
    if (g_sceneId == 0x102) {
        if (--g_9bda38 <= 0) {
            FUN_0016a8b0(0, arg);
            g_9b4820 = 0;
            g_9bda40 = 300;
            scene_change(FUN_003106e0, arg);
            return;
        }
    }
    g_9bda40--;
    if ((g_1d4d918 & 0x40) || g_9bda40 <= 0 || g_gameMode == 8) {
        if (g_gameMode != 7 || !FUN_00353f20(arg)) {
            FUN_0016a8b0(0, arg);
            g_9b4820 = 0;
            g_9bda40 = 300;
            scene_change(FUN_003106e0, arg);
        }
    }
}
