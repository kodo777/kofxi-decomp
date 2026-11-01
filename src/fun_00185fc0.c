#include "symbols.h"

typedef struct N185fc0 { char pad[0xdc]; unsigned dc; char pad2[0x3ec - 0xe0]; unsigned char b3ec; } N185fc0;
extern char g_9bdb7b[];

/* FUN_00185fc0 0x185FC0, 304 bytes */
void FUN_00185fc0(N185fc0 *p)
{
    switch (p->b3ec) {
    case 0:
    case 0x10:
    case 0x20:
    case 0x30:
        g_9bdb7b[((p->dc & 0xc) >> 2) * 0x248] = 0;
        break;
    case 0x40:
        g_9bdb7b[((p->dc & 0xc) >> 2) * 0x248] = 1;
        break;
    case 0x50:
        g_9bdb7b[((p->dc & 0xc) >> 2) * 0x248] = 2;
        break;
    case 0x60:
        g_9bdb7b[((p->dc & 0xc) >> 2) * 0x248] = 3;
        break;
    }
}
