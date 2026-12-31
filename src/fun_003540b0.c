#include "symbols.h"
extern void menu_backgroundTask(void);

typedef struct {
    int pad0;
    int pad4;
    int a;
    int b;
    int c;
    int d;
} TaskData;


extern unsigned char g_1dfbf18;
extern char s_405580[];
extern char s_352240[];
extern void file_invalidateLoadCache(void);
extern void stage_stopCameraAnim(int a, TaskData *b);

/* scene_ChallengeSelectEnter 0x3540B0, 176 bytes */
/* desc: sets game mode 7 and the menu backdrop, then makes the challenge select scene current */
void scene_ChallengeSelectEnter(void)
{
    TaskData *d;
    int v;
    scene_MainMenu_E();
    file_invalidateLoadCache();
    g_1dde818 = 0;
    g_1dde820 = 19;
    d = task_create(menu_backgroundTask, s_405580, 0, 52, 0)->work;
    v = g_1ddea78;
    d->a = v;
    d->c = 90;
    d->b = 1;
    d->c = 0;
    d->d = 0;
    stage_stopCameraAnim(v, d);
    g_gameMode = 7;
    g_1dfbf18 = 1;
    scene_setCurrent((int)s_352240);
}
