/* NON-MATCHING best attempt: 92.9%: switch+3 loops right; CW CSEs masked u16 id across the switch (target re-does andi a1,0xffff after each r test and recomputes id*10), 16 bytes short; tried u16 param, int param+cast macro, ptr vs indexed loops, id*5*2 */
#include "symbols.h"

/* FUN_00131e40 0x131E40, 1024 bytes */
#define id ((unsigned short)id_)
int FUN_00131e40(int player, int id_, int flag)
{
    int r = 0;
    int i;
    unsigned char *p;

    if (flag) {
        if (g_35c550[id * 10] == -1) {
            r = 1;
        }
    }
    if (g_35c550[id * 5 * 2] > 0) {
        switch (id) {
        case 33:
            if (!(g_415a98 & 0x1)) r = 1;
            if (g_9ba210 & 0x1) r = 0;
            break;
        case 34:
            if (!(g_415a98 & 0x2)) r = 1;
            if (g_9ba210 & 0x2) r = 0;
            break;
        case 35:
            if (!(g_415a98 & 0x4)) r = 1;
            if (g_9ba210 & 0x4) r = 0;
            break;
        case 36:
            if (!(g_415a98 & 0x8)) r = 1;
            if (g_9ba210 & 0x8) r = 0;
            break;
        case 37:
            if (!(g_415a98 & 0x10)) r = 1;
            if (g_9ba210 & 0x10) r = 0;
            break;
        case 38:
            if (!(g_415a98 & 0x20)) r = 1;
            if (g_9ba210 & 0x20) r = 0;
            break;
        case 39:
            if (!(g_415a98 & 0x40)) r = 1;
            if (g_9ba210 & 0x40) r = 0;
            break;
        case 40:
            if (!(g_415a98 & 0x80)) r = 1;
            break;
        case 41:
            if (!(g_415a98 & 0x100)) r = 1;
            break;
        case 42:
            if (!(g_415a98 & 0x200)) r = 1;
            break;
        case 43:
            if (!(g_415a98 & 0x400)) r = 1;
            break;
        case 44:
            if (!(g_415a98 & 0x800)) r = 1;
            break;
        case 45:
            if (!(g_415a98 & 0x1000)) r = 1;
            break;
        case 46:
            if (!(g_415a98 & 0x2000)) r = 1;
            break;
        case 47:
            break;
        }
    }
    if (r == 0 && !(g_9ba210 & 0x80)) {
        for (i = 0; i < 3; i++) {
            if (id == ((unsigned char *)g_sides)[player * 584 + i * 32 + 0x150]) r = 1;
        }
    }
    if (r == 0 && id == 47) {
        for (i = 0; i < 3; i++) {
            if (((unsigned char *)g_sides)[player * 584 + i * 32 + 0x150] == 30) r = 1;
        }
    }
    if (r == 0 && id == 30) {
        for (i = 0; i < 3; i++) {
            if (((unsigned char *)g_sides)[player * 584 + i * 32 + 0x150] == 47) r = 1;
        }
    }
    return r;
}
