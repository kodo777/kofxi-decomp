#include "symbols.h"
#include "camera.h"

typedef struct { char p0[2]; short s2; char p1[0x18]; int i1c; char p2[0x538 - 0x20]; unsigned f538; } S182020;


/* desc: Succeeds when a rising actor reaches the camera top margin, then resets its height to 0x2A0 and stops vertical speed. */
int actor_branchCondReachedCamTop(S182020 *p) {
    unsigned char c = 0;
    if (((p->f538 & 0xF0000) >> 16) == 4) {
        if (p->i1c >= 0) c = 1;
    } else if (p->i1c > 0) c = 1;
    if (c) {
        if (p->s2 <= g_cam.marginTop) {
            p->s2 = 0x2A0;
            p->i1c = 0;
            return 1;
        }
    }
    return 0;
}
