#include "symbols.h"

extern char s_403618[];
extern int g_9bda48;
extern int g_9bda10;
extern int FUN_0030d7d0(void);
extern void FUN_003208d0(void);
extern int FUN_00320900(void);
extern int FUN_00320d60(void);
extern void FUN_00351940(int a);
extern void FUN_0019b8c0(int a, int b, double c, int d, char *e);

/* FUN_0030d830 0x30D830, 576 bytes */
void FUN_0030d830(int arg0)
{
    if (FUN_0030d7d0() != 0) {
        switch (g_9bda48) {
        case 0:
        case 1:
            FUN_003208d0();
            FUN_0019b800(-1);
            FUN_0019b8c0(14, 14, 15.5, 12, s_403618);
            g_9bdae0 |= 2;
            g_9bda48 += 1;
            break;
        case 2:
            if (FUN_00320d60() != 0) {
                g_9bda48 += 1;
            }
            break;
        case 3:
            if ((g_9bdb10 & 3) == 3) {
                g_9bda10 += 1;
            }
            if (g_gameMode == 13) {
                FUN_00351940((int)FUN_0030da70);
            } else {
                scene_change((SceneFn)FUN_0030da70, arg0);
            }
            g_9bda48 = 0;
            break;
        }
    } else {
        switch (g_9bda48) {
        case 0:
            FUN_003208d0();
            g_9bda48 += 1;
            break;
        case 1:
            if (FUN_00320900() != 0) {
                g_9bda48 += 1;
            }
            break;
        case 2:
            if ((g_9bdb10 & 3) == 3) {
                g_9bda10 += 1;
            }
            if (g_gameMode == 13) {
                FUN_00351940((int)FUN_0030da70);
            } else {
                scene_change((SceneFn)FUN_0030da70, arg0);
            }
            g_9bda48 = 0;
            break;
        }
    }
}
