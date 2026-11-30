#include "symbols.h"

/* obj_scriptOpUpdateIfAnimSet 0x32B160, 48 bytes */
/* desc: Script opcode that runs the object's per-frame animation, motion and draw update if an animation has been set. */
int obj_scriptOpUpdateIfAnimSet(int a, char *obj)
{
    if (obj[700] != 0) {
        obj_updateAnimMoveDraw(obj);
    }
    return 0;
}
