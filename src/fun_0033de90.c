#include "symbols.h"
extern int FUN_00128ef8(void);
extern unsigned char g_1dde84e;

/* menu_pickRandomPoolChara 0x33DE90, 128 bytes */
/* desc: Picks a random unused entry from the random character pool and marks it used. */
int menu_pickRandomPoolChara(void)
{
    int r;
    do {
        r = FUN_00128ef8() % 48;
    } while (g_1dde830[r] == 0xFF);
    g_1dde830[r] = 0xFF;
    if (r == 30 || r == 47) {
        g_1dde84e = 0xFF;
        g_1dde85f = 0xFF;
    }
    return r;
}
