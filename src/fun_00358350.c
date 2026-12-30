#include "symbols.h"
extern unsigned char g_9ba220;
extern void gfx_setStillFadeByFrame(int);
extern void gfx_queueStillDraw(void);

/* desc: Shows the loaded new challenger still image with a fade in and out by frame number, then sets the done flag g_9ba220 after
 * 194 frames and ends itself. */
void scene_NewChallengerNoticeTask(Task *t)
{
    unsigned *w = (unsigned *)t->work;
    gfx_setStillFadeByFrame(*w);
    (*w)++;
    gfx_queueStillDraw();
    if (*w >= 194) {
        g_9ba220 = 1;
        task_destroy(t);
    }
}
