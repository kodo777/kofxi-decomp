#include "symbols.h"
extern int FUN_00128ef8(void);

extern short g_92efd0;
extern char g_92f310[];
extern signed char g_92f338;
extern signed char g_9bd9f8;

/* stage_selectForFight 0x150940, 608 bytes */
/* desc: Chooses g_stageId for the coming fight according to game mode, settings and random numbers. */
void stage_selectForFight(void)
{
    g_92efd0 = 0;
    if (g_gameMode == 13) {
        net_selectStage();
        return;
    }
    if (g_9ba208 & 0x100000) {
        g_stageId = g_92f338;
    } else if (g_gameMode == 8) {
        if (g_practice.o9 == 17) {
            g_stageId = (unsigned)(17.0 * FUN_00128ef8() / 2147483648.0);
        } else {
            g_stageId = g_practice.o9;
        }
    } else if (g_gameMode == 7) {
        g_stageId = FUN_00128ef8() % 9;
    } else if (g_sceneId == 258) {
        if (g_settings.arcadeMode == 1) {
            g_stageId = FUN_00128ef8() % 7;
        } else {
            g_stageId = FUN_00128ef8() % 15;
        }
        if (g_stageId >= 7) {
            g_stageId += 2;
        }
    } else if ((g_9bdb10 & 3) == 3) {
        if (g_settings.arcadeMode == 1) {
            g_stageId = FUN_00128ef8() % 7;
        } else {
            g_stageId = (unsigned)(17.0 * FUN_00128ef8() / 2147483648.0);
        }
    } else if (g_9bd9f8 >= 8) {
        g_stageId = g_92f310[0];
    } else {
        g_stageId = g_92f310[g_9bd9f8];
    }
}
