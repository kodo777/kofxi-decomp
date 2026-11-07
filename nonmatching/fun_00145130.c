/* NON-MATCHING best attempt: best 97.5%: load order of a[0]/a[2]/a[1] (target 0,4,2) and missing 'move a0,v0' after FUN_00142270 call; tried hoisting locals, temp for call result, int/ushort types */
#include "symbols.h"

extern int FUN_0018a010(int p);
extern int FUN_00142270(int obj);
extern void obj_dispatchFlagHandlers(int obj, int v);

/* FUN_00145130 0x145130, 192 bytes */
int FUN_00145130(unsigned short *a, int obj)
{
    int o;
    unsigned short lo = a[0];
    unsigned short t = a[2];
    int v = lo | (a[1] << 16);
    t = t;
    if (*(unsigned char *)(obj + 1080) & 2) {
        o = obj;
        switch (t) {
        case 0:
            break;
        case 1:
            o = FUN_0018a010(*(int *)(obj + 220));
            break;
        }
        if (*(int *)(obj + 220) & 0x1e03c00) {
            o = FUN_00142270(o);
            obj_dispatchFlagHandlers(o, v);
        } else {
            obj_dispatchFlagHandlers(o, v);
        }
    }
    return 3;
}
