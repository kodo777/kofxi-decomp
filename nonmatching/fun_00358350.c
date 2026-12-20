/* NON-MATCHING best attempt: seed from the 2026-12-21 library-label audit pilot (relabelled game): exact match in the pilot compare, 104 B of code then zero padding to 0x358400 (not yet fn.py check). */
#include "symbols.h"
extern unsigned char g_9ba220;
extern void gfx_setStillFadeByFrame(int);
extern void gfx_queueStillDraw(void);

void FUN_00358350(Task *t)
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
