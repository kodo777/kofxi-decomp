#include "symbols.h"

void FUN_0018f420(void *);

/* FUN_0018f1f0 0x18F1F0, 192 bytes */
void FUN_0018f1f0(unsigned short id)
{
    unsigned char *p = &g_9bbc40[id];
    unsigned char i = *p;
    if (i != 0xFF) {
        CharRes *r = &g_charRes[i];
        if (r->f14 != 0) {
            FUN_0018f420(&r->f14);
        }
        if (r->f78 != 0) {
            FUN_0018f420(&r->f78);
        }
        charRes_clear(r);
        *p = 0xFF;
        g_charSlot[id] = 0xFF;
    }
}
