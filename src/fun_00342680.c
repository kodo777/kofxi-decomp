#include "symbols.h"
extern void menu_loadGraphics(int, int);
extern void menu_backgroundTask(void);

typedef struct TData { int p0, p4, p8, pC, p10, p14; } TData;

extern void pool_resetSlots9eb900(void);
extern void file_resetSceneResources(void);
extern void task_initPool(void);
extern int scene_setInitial(void (*fn)(void), int b, int c, int d, int e);
extern char s_404f08[];

/* scene_GalleryReturnFromDemo 0x342680, 240 bytes */
/* desc: Scene state run after a gallery demo ends that reloads resources and returns to the demo list. */
void scene_GalleryReturnFromDemo(void)
{
    TData *d;
    pool_resetSlots9eb900();
    file_resetSceneResources();
    menu_loadGraphics(0, 6);
    menu_loadGraphics(2, 12);
    scene_setInitial(scene_GalleryDemoSelect, 0, 0, 0, 0);
    task_initPool();
    g_1dde7e8 = 255;
    g_1ddea60 = 1;
    g_1dde820 = 17;
    d = task_create(menu_backgroundTask, s_404f08, 0, 52, 0)->work;
    d->p8 = g_1ddea78;
    d->p10 = 90;
    d->pC = 1;
    d->p10 = 0;
    d->p14 = 0;
    g_1dde818 = 0;
    menu_createBackdropTask();
    g_9bdae0 |= 2;
}
