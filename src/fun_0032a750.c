#include "symbols.h"

#define S16(o) (*(unsigned short *)((char *)p + (o)))
#define S32(o) (*(int *)((char *)p + (o)))
#define S8(o) (*(char *)((char *)p + (o)))

/* obj_scriptInitState 0x32A750, 112 bytes */
/* desc: Initialises all the script-related fields of a newly created scripted object. */
void obj_scriptInitState(void *p)
{
    S16(0x88) = 0xffff;
    S8(0x274) = 3;
    S32(0x234) = 0;
    S32(0x238) = 0;
    S16(0x242) = 0;
    S16(0x244) = 0;
    S16(0x246) = 0;
    S16(0x248) = 0;
    S32(0x24c) = 0;
    S16(0x250) = 0;
    S16(0x252) = 0;
    S16(0x254) = 0;
    S16(0x256) = 0;
    S16(0x26a) = 0;
    S16(0x26c) = 0;
    S16(0x26e) = 0;
    S16(0x270) = 0;
    S16(0x272) = 0;
    S16(0x23c) = 0;
    S16(0x23e) = 0;
    S32(0x22c) = 0;
    S32(0x230) = 0;
    S8(0x2bc) = 0;
}
