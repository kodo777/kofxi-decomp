/* NON-MATCHING best attempt: best 97.8%: only diff is the dead 'move a0,v0' at 0x1451c0 (else block needs a 2nd predecessor). 2026-12-15 tried, no gain: return 3 inside the mask-then 91.8 (separate li v0,3); goto dflt/out labels 97.8 (goto-only block merged, still 1 pred); switch(mask){default: owner path; case 0: plain} 91.1 (size right at 180 bytes but jal owner's slot becomes nop and the move goes to the wrong block); switch case 0 first 91.9; empty 'if (v) {}' at the head of the else 97.8 (folded away). Untried: a real path into the else from earlier code, e.g. switch(t) default / case 0 falling into a shared dispatch(o,v) */
#include "symbols.h"

extern int side_getPointActor(int p, int hi, int lo);
extern int actor_getOwnerActor(int obj);
extern void obj_dispatchFlagHandlers(int obj, int v);

/* FUN_00145130 0x145130, 192 bytes */
int FUN_00145130(unsigned short *a, int obj)
{
    int o;
    unsigned short lo = a[0];
    unsigned short hi = a[1];
    int v = lo | (hi << 16);
    unsigned short t = a[2];
    if (*(unsigned char *)(obj + 1080) & 2) {
        o = obj;
        switch (t) {
        case 0:
            break;
        case 1:
            o = side_getPointActor(*(int *)(obj + 220), hi, lo);
            break;
        }
        if (*(int *)(obj + 220) & 0x1e03c00) {
            obj_dispatchFlagHandlers(actor_getOwnerActor(o), v);
        } else {
            obj_dispatchFlagHandlers(o, v);
        }
    }
    return 3;
}
