#include "symbols.h"

extern short *side_getPointActor(int);

/* FUN_0018b4f0 0x18B4F0, 128 bytes */
void FUN_0018b4f0(Actor *obj)
{
    short *p = side_getPointActor(obj->id);
    short a, b;
    obj->flags498 &= ~1;
    b = *p;
    a = obj->s000;
    if (a != b) {
        if (obj->b8c & 2) {
            if (b > a) {
                return;
            }
        } else {
            if (a > b) {
                return;
            }
        }
        obj->flags498 |= 1;
    }
}
