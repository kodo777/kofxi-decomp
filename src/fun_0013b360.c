#include "symbols.h"
void FUN_0013b290(void);

extern unsigned char g_415bf0;
extern unsigned char g_415bc0[];

/* menu_drawRandomChara 0x13B360, 192 bytes */
/* desc: Returns the next chara id from a 47-entry random bag, skipping empty slots and refilling the bag when exhausted. */
unsigned char menu_drawRandomChara(void)
{
    unsigned char *p;

    if ((unsigned)g_415bf0 >= 47U) {
        g_415bf0 = 0;
        FUN_0013b290();
    }
    p = g_415bc0;
    p += g_415bf0;
    while (*p == 0xFF) {
        g_415bf0++;
        p++;
        if ((unsigned)g_415bf0 >= 47U) {
            g_415bf0 = 0;
            FUN_0013b290();
            p = g_415bc0;
        }
    }
    g_415bf0++;
    return *p;
}
