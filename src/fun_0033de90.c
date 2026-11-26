#include "symbols.h"

extern int FUN_00128ef8(void);
extern unsigned char g_1dde84e;

/* FUN_0033de90 0x33DE90, 128 bytes */
int FUN_0033de90(void)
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
