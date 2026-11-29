#include "symbols.h"

/* obj_animResetFrame 0x329FF0, 32 bytes */
typedef struct {
    char pad[12];
    short s0c;
    short s0e;
    char b10;
    char b11;
    char b12;
    char b13;
    char b14;
} Obj329ff0;

/* desc: Clears the frame index, timer and counters of a scripted object's animation state. */
void obj_animResetFrame(Obj329ff0 *p)
{
    p->b10 = 0;
    p->b11 = 0;
    p->b12 = 0;
    p->b13 = 0;
    p->s0c = 0;
    p->s0e = 0;
    p->b14 = 0;
}
