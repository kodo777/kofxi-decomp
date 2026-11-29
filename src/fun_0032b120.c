#include "symbols.h"

typedef struct {
    char pad0[0x234];
    int f234;
    char pad1[0x274 - 0x238];
    unsigned char f274;
} S32b120;

/* obj_scriptOpEndStep 0x32B120, 64 bytes */
/* desc: Script opcode that ends this frame's interpretation, moving the resume point past itself only when the step is flagged
 * finished. */
int obj_scriptOpEndStep(int a0, S32b120 *p)
{
    if (p->f274 & 4) {
        p->f234 = a0;
        p->f274 &= 0xFB;
        p->f274 |= 2;
    } else {
        p->f274 &= 0xFD;
    }
    return 0x10;
}
