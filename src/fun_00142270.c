#include "symbols.h"

extern int side_getExtraTaskByIndex(unsigned a, unsigned char b);
extern int side_getMemberActor(int a);

/* FUN_00142270 0x142270, 80 bytes */
int FUN_00142270(Actor *obj)
{
    unsigned a = *(unsigned *)(((int)obj) + 220);
    if (a & 0x1e00000) {
        return *(int *)(side_getExtraTaskByIndex(a, obj->b5f1) + 16);
    }
    return side_getMemberActor(a);
}
