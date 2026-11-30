#include "symbols.h"

/* actor_getAnimGroup 0x183AD0, 368 bytes */
/* desc: Maps the actor's value at 0xEC to a group number from 0 to 5. */
int actor_getAnimGroup(void *p)
{
    switch (*(unsigned short *)((char *)p + 0xEC)) {
    case 0x27: case 0x2B: case 0x2F: case 0x33:
        return 0;
    case 0x28: case 0x2C: case 0x30: case 0x34:
        return 1;
    case 0x29: case 0x2D: case 0x31: case 0x35:
        return 2;
    case 0x2A: case 0x2E: case 0x32: case 0x36:
        return 3;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 0x25: case 0x26:
        return 4;
    }
    return 5;
}
