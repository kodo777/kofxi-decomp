#include "symbols.h"

extern int FUN_001a80e8(void);
extern void FUN_001a8108(int *);
extern void FUN_002099d0(SceneFn);
extern int g_1dfbe80;
extern void FUN_00345690(void);
extern void FUN_003457e0(void);
extern void FUN_00344380(void);

/* FUN_00345b20 0x345B20, 464 bytes */
void FUN_00345b20(void)
{
    struct { int v; char pad[780]; } s;
    if (FUN_001a80e8() == 0) {
        FUN_001a8108(&s.v);
        if (s.v < 0) {
            switch (s.v) {
            case -15:
                g_1dfbe90 = 46;
                FUN_00156350((int)FUN_003457e0, (SceneFn)FUN_00344380);
                return;
            case -1:
            case -14:
                g_1dfbe90 = 48;
                FUN_00156350((int)FUN_003457e0, (SceneFn)FUN_00344380);
                return;
            case -100:
                g_1dfbe90 = 36;
                FUN_00156350((int)FUN_00345690, (SceneFn)FUN_00344380);
                return;
            case -21:
                g_1dfbe80 = 0;
                FUN_002099d0(g_92f78c);
                return;
            case -9:
            case -10:
            case -11:
                g_1dfbe90 = 55;
                FUN_00156350((int)FUN_00345690, (SceneFn)FUN_00344380);
                return;
            case -8:
                g_1dfbe90 = 55;
                FUN_00156350((int)FUN_00345690, (SceneFn)FUN_00344380);
                return;
            default:
                g_1dfbe90 = 53;
                FUN_00156350((int)FUN_00345690, (SceneFn)FUN_00344380);
                return;
            }
        } else {
            g_1dfbe80 = s.v;
            FUN_002099d0(g_92f78c);
        }
    }
}
