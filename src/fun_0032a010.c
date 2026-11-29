#include "symbols.h"

/* obj_animInit 0x32A010, 32 bytes */
typedef struct {
    int w0;
    int w4;
    short s8;
    short sa;
} Obj32a010;

extern void obj_animResetFrame(Obj32a010 *p);

/* desc: Clears a scripted object's whole animation state. */
void obj_animInit(Obj32a010 *p)
{
    p->w0 = 0;
    p->w4 = 0;
    p->s8 = 0;
    p->sa = 0;
    obj_animResetFrame(p);
}
