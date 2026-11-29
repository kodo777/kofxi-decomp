#include "symbols.h"

/* side_getH12 0x18ADE0, 48 bytes */
/* desc: Returns the h12 field of the side given by the id bits, the getter for side_setH12. */
unsigned short side_getH12(unsigned int arg)
{
    return g_sides[(arg & 0xc) >> 2].h12;
}
