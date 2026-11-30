#include "symbols.h"

extern int stage_outcode(char *p);
extern int cam_outcode(char *p);
extern int actor_requestScriptJump(char *p, unsigned short v);

/* bullet_cmdBranchIfOutside 0x144BB0, 128 bytes */
/* desc: Script command that jumps to the given step when the object is outside the stage bounds or the camera view, as its second
 * argument selects. */
int bullet_cmdBranchIfOutside(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    if (a[1] != 0) {
        if ((unsigned short)stage_outcode(b)) {
            actor_requestScriptJump(b, v);
        }
    } else if ((unsigned short)cam_outcode(b)) {
        actor_requestScriptJump(b, v);
    }
    return 2;
}
