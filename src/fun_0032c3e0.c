#include "symbols.h"

extern void director_setScriptDepthRamp(unsigned short a,int b, int c, float f0, float f1);

/* desc: Script op that, when the object is flagged, creates a director control task for an id and places it using the object's
 * position. */
int obj_scriptOpStartDirectorCtrl(unsigned short *a0, char *a1)
{
    unsigned short id = *a0;
    if (((unsigned char *)a1)[0x274] & 2) {
        char *r;
        int i = id & 0xffff;
        r = director_createCtrlTask(i, 2, 1);
        if (r) {
            director_setScriptDepthRamp(id, 2, 1, *(float *)(a1 + 4), 0.001f);
            *(short *)(*(char **)(r + 0x10) + 0x1a) = *(unsigned char *)(a1 + 0x79);
            director_setCtrlOffset(i, *(short *)(a1 + 0), *(short *)(a1 + 2), 1);
        }
    }
    return 1;
}
