#include "symbols.h"

/* desc: Returns 1 if any of the tested unlock bits in g_debugFlags or the chara unlock mask g_415a98 is set. */
int menu_hasAnyCharaUnlock(void) {
    int r = 0;
    if (g_debugFlags & 0x1) r = 1;
    if (g_debugFlags & 0x2) r = 1;
    if (g_debugFlags & 0x4) r = 1;
    if (g_debugFlags & 0x8) r = 1;
    if (g_debugFlags & 0x10) r = 1;
    if (g_debugFlags & 0x20) r = 1;
    if (g_debugFlags & 0x40) r = 1;
    if (g_415a98 & 0x1) r = 1;
    if (g_415a98 & 0x2) r = 1;
    if (g_415a98 & 0x4) r = 1;
    if (g_415a98 & 0x8) r = 1;
    if (g_415a98 & 0x10) r = 1;
    if (g_415a98 & 0x20) r = 1;
    if (g_415a98 & 0x40) r = 1;
    if (g_415a98 & 0x80) r = 1;
    if (g_415a98 & 0x100) r = 1;
    if (g_415a98 & 0x200) r = 1;
    if (g_415a98 & 0x400) r = 1;
    if (g_415a98 & 0x800) r = 1;
    if (g_415a98 & 0x1000) r = 1;
    if (g_415a98 & 0x2000) r = 1;
    return r;
}
