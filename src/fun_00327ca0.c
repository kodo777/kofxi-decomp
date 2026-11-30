#include "symbols.h"

extern T_1dcd810 *director_getSpriteSlot(int a, int b);

/* director_getScriptData 0x327CA0, 80 bytes */
/* desc: Returns a pointer to a numbered sub-script through the offset table in a script's data. */
unsigned short *director_getScriptData(unsigned short a, unsigned short b, int c)
{
    unsigned short *base = (unsigned short *)director_getSpriteSlot(a, c)->a;
    unsigned int v = base[b + 5];
    return (unsigned short *)((char *)base + (unsigned short)(v >> 1) * 2);
}
