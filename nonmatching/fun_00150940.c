/* NON-MATCHING best attempt: best ~95%: switch(g_gameMode) + local r; remaining diff: in mod cases (%7/%15/%9) target keeps constant+result in a0 and stores immediately, ours uses v1/a1; (unsigned)double for dptoul with 17.0; tried shared r single store, no-switch, reloading g_stageId */
#include "symbols.h"

extern short g_92efd0;
extern char g_92f310[];
extern signed char g_92f338;
extern signed char g_9bd9f8;
extern int FUN_00128ef8(void);
extern void FUN_00350d10(void);

/* FUN_00150940 0x150940, 608 bytes */
void FUN_00150940(void)
{
    int r;
    g_92efd0 = 0;
    if (g_gameMode == 13) {
        FUN_00350d10();
        return;
    }
    if (g_9ba208 & 0x100000) {
        g_stageId = g_92f338;
        return;
    }
    switch (g_gameMode) {
    case 8:
        if (g_9cb249 == 17) {
            r = (unsigned)(17.0 * FUN_00128ef8() / 2147483648.0);
            g_stageId = r;
        } else {
            g_stageId = g_9cb249;
        }
        break;
    case 7:
        r = FUN_00128ef8() % 9;
        g_stageId = r;
        break;
    default:
        if (g_sceneId == 258) {
            if (g_92f35b == 1) {
                r = FUN_00128ef8() % 7;
            } else {
                r = FUN_00128ef8() % 15;
            }
            g_stageId = r;
            if ((signed char)r >= 7) {
                g_stageId = (signed char)r + 2;
            }
        } else if ((g_9bdb10 & 3) == 3) {
            if (g_92f35b == 1) {
                r = FUN_00128ef8() % 7;
            } else {
                r = (unsigned)(17.0 * FUN_00128ef8() / 2147483648.0);
            }
            g_stageId = r;
        } else if (g_9bd9f8 >= 8) {
            g_stageId = g_92f310[0];
        } else {
            g_stageId = g_92f310[g_9bd9f8];
        }
        break;
    }
}
