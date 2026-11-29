#include "symbols.h"

/* bullet_placeAtOwner 0x164740, 128 bytes */
/* desc: sets position to owner position plus offset, mirrored by the owner's flip flags */
void bullet_placeAtOwner(char *a, char *b)
{
    unsigned short x, y;
    unsigned char f;

    if (a != 0 && b != 0) {
        f = *(unsigned char *)(b + 0x8c);
        if (f & 2) {
            x = *(unsigned short *)(a + 0x5ec);
        } else {
            x = -*(short *)(a + 0x5ec);
        }
        if (f & 1) {
            y = *(unsigned short *)(a + 0x5ee);
        } else {
            y = -*(short *)(a + 0x5ee);
        }
        *(short *)(a + 0) = *(short *)(b + 0) + x;
        *(short *)(a + 2) = *(short *)(b + 2) + y;
        *(int *)(a + 0x48) = 0;
        *(int *)(a + 0x4c) = 0;
    }
}
