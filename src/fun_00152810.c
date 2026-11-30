#include "symbols.h"

/* desc: Initialises the drawing fields of an object's part quad. */
void obj_initPartQuad(int *p)
{
    p[30] = 0;
    p[1] = (int)s_35e7b8;
    p[31] = 1;
    *(unsigned char *)((char *)p + 0x8a) = 0;
    *(short *)((char *)p + 0x86) = 0;
    *(short *)((char *)p + 0x88) = 0;
}
