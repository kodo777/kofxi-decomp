#include "symbols.h"

extern void obj_animUpdate(void *p);
extern void obj_paramStep(void *p, void *q, int r);
extern void fx_paramStep(void *p);
extern void obj_markInsideBounds(void *p);
extern void stage_queueObject(void *p);

/* fun_001520e0 0x1520E0, 112 bytes */
/* desc: Unless paused, updates the object's animation, motion and parameter step, marks its bounds flags and queues it on the
 * object list. */
void obj_updateAnimMoveDraw(char *p)
{
    if (!(g_92f348 & 2)) {
        obj_animUpdate(p);
        obj_paramStep(p, p + 0x124, *(unsigned char *)(p + 0x78));
        fx_paramStep(p + 0x4c);
        *(float *)(p + 0x7c) = *(float *)(p + 0x4c);
        *(float *)(p + 0x80) = *(float *)(p + 0x50);
        obj_markInsideBounds(p);
        stage_queueObject(p);
    }
}
