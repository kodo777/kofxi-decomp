#include "symbols.h"

/* menu_isCharaUnavailable 0x131E40, 1024 bytes */
static inline int sub(unsigned short id, int flag)
{
    int r = 0;

    if (flag) {
        if (*(signed char *)g_35c550[id] == -1) {
            r = 1;
        }
    }
    if (*(signed char *)g_35c550[id] > 0) {
        switch (id) {
        case 33:
            if (!(g_415a98 & 0x1)) r = 1;
            if (g_debugFlags & 0x1) r = 0;
            break;
        case 34:
            if (!(g_415a98 & 0x2)) r = 1;
            if (g_debugFlags & 0x2) r = 0;
            break;
        case 35:
            if (!(g_415a98 & 0x4)) r = 1;
            if (g_debugFlags & 0x4) r = 0;
            break;
        case 36:
            if (!(g_415a98 & 0x8)) r = 1;
            if (g_debugFlags & 0x8) r = 0;
            break;
        case 37:
            if (!(g_415a98 & 0x10)) r = 1;
            if (g_debugFlags & 0x10) r = 0;
            break;
        case 38:
            if (!(g_415a98 & 0x20)) r = 1;
            if (g_debugFlags & 0x20) r = 0;
            break;
        case 39:
            if (!(g_415a98 & 0x40)) r = 1;
            if (g_debugFlags & 0x40) r = 0;
            break;
        case 40:
            break;
        case 41:
            if (!(g_415a98 & 0x80)) r = 1;
            break;
        case 42:
            if (!(g_415a98 & 0x100)) r = 1;
            break;
        case 43:
            if (!(g_415a98 & 0x200)) r = 1;
            break;
        case 44:
            if (!(g_415a98 & 0x400)) r = 1;
            break;
        case 45:
            if (!(g_415a98 & 0x800)) r = 1;
            break;
        case 46:
            if (!(g_415a98 & 0x1000)) r = 1;
            break;
        case 47:
            if (!(g_415a98 & 0x2000)) r = 1;
            break;
        }
    }
    return r;
}

static inline int team(int player, unsigned short id, int r)
{
    int i;

    if (r == 0 && !(g_debugFlags & 0x80)) {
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

/* desc: returns 1 if the chara is locked or already in the side's team */
int menu_isCharaUnavailable(player, id, flag)   /* K&R-style definition: its callers declare (int, int, int) and pass ids unmasked */
    int player;
    unsigned short id;
    int flag;
{
    int r;

    r = sub(id, flag);
    return team(player, id, r);
}
