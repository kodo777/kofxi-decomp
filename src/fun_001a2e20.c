#include "symbols.h"

extern char g_9cb250[];
extern char s_366400[];
extern void *FUN_00127120(void *d, const void *s, int n);

/* fun_001a2e20 0x1A2E20, 96 bytes */
/* desc: Restores one player's default button assignments and turns the vibration setting off. */
void pad_setDefaultKeyConfig(unsigned char idx)
{
    int off = idx * 9;
    FUN_00127120(g_9cb250 + off, s_366400, 8);
    g_9cb258[off] = 0;
}
