#include "symbols.h"
extern int g_1d11db8;
extern void scene_NewChallengerNoticeTask();

/* scene_NewChallenger 0x358030, 272 bytes */
/* desc: Takes the next pending unlock, loads its PLUS\NEW%02X.DAT image and creates the NEW_CHALLENGER task. */
void scene_NewChallenger(int a)
{
    char buf[64];
    unsigned short i;
    int bit;
    task_initPool();
    g_1d11db8 = heap_allocFirstFit64(0x140000);
    for (i = 0; i < 16; i++) {
        bit = 1 << i;
        if (g_9e9718 & bit) {
            g_9e9718 &= (bit ^ 0xFFFF) & 0xFFFF;
            if (i < 14) {
                g_9bec80 |= bit & 0xFFFF;
            }
            break;
        }
    }
    FUN_001297c8(buf, "PLUS\\NEW%02X.DAT", i);
    file_loadDataSync(buf, g_1d11db8);
    *(int *)task_create(scene_NewChallengerNoticeTask, "NEW_CHALLENGER", 2, 4, 0)->work = 0;
    g_9ba220 = 0;
    scene_change((SceneFn)scene_NewChallengerWait, a);
}
/* scene_NewChallengerAllUnlocked 0x358140, 160 bytes */
/* desc: Shows the extra NEW10.DAT notice through the NEW_CHALLENGER task once everything is unlocked. */
void scene_NewChallengerAllUnlocked(int a)
{
    char buf[64];
    task_initPool();
    g_1d11db8 = heap_allocFirstFit64(0x140000);
    FUN_001297c8(buf, "PLUS\\NEW%02X.DAT", 16);
    file_loadDataSync(buf, g_1d11db8);
    *(int *)task_create(scene_NewChallengerNoticeTask, "NEW_CHALLENGER", 2, 4, 0)->work = 0;
    g_9ba220 = 0;
    scene_change((SceneFn)scene_NewChallengerAllUnlockedWait, a);
}
