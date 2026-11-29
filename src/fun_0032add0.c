#include "symbols.h"

extern int obj_animIsLastFrameDone(char *p);
extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJumpAfterAnimLoops 0x32ADD0, 144 bytes */
/* desc: Script opcode that switches script once the animation has ended and played the given number of times. */
int obj_scriptOpJumpAfterAnimLoops(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short n = a[1];
    char *p;
    if (n != 0) {
        n = n - 1;
    }
    p = b + 0x124;
    if (obj_animIsLastFrameDone(p)) {
        if (n > *(unsigned char *)(p + 17)) {
        } else {
            obj_scriptRequest(b, v);
        }
    }
    return 2;
}
