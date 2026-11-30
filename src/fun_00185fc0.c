#include "symbols.h"

typedef struct N185fc0 { char pad[0xdc]; unsigned dc; char pad2[0x3ec - 0xe0]; unsigned char b3ec; } N185fc0;

/* side_setContactClass 0x185FC0, 304 bytes */
/* desc: Stores a class from 0 to 3 in the actor's side record according to its byte 0x3EC. */
void side_setContactClass(N185fc0 *p)
{
    switch (p->b3ec) {
    case 0:
    case 0x10:
    case 0x20:
    case 0x30:
        g_sides[(p->dc & 0xc) >> 2].b2b = 0;
        break;
    case 0x40:
        g_sides[(p->dc & 0xc) >> 2].b2b = 1;
        break;
    case 0x50:
        g_sides[(p->dc & 0xc) >> 2].b2b = 2;
        break;
    case 0x60:
        g_sides[(p->dc & 0xc) >> 2].b2b = 3;
        break;
    }
}
