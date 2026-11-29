#include "symbols.h"

extern unsigned char g_4159a8[];
extern unsigned char g_4159b0;
extern unsigned char g_4159b1;
extern unsigned char g_4159b8;
extern int g_415950;

static inline void swapSlot(unsigned char *cur, unsigned char val)
{
    unsigned char k = *(volatile unsigned char *)cur;
    int i;

    for (i = 0; i < 3; i++) {
        if (g_4159a8[i] == 0xff) {
            g_4159a8[i] = val;
            g_4159a8[k] = 0xff;
            *cur = i | 0x80;
            break;
        }
    }
}

/* scene_CharaSelectLoop 0x130FA0, 352 bytes */
/* desc: per-frame handler set by scene_CharaSelect; changes to exit when the done flag is set */
void scene_CharaSelectLoop(int arg)
{
    g_4159b0 &= 0x7f;
    g_4159b1 &= 0x7f;
    if (g_4159b8 & 1) {
        swapSlot(&g_4159b0, 0);
    } else {
        swapSlot(&g_4159b1, 1);
    }
    g_4159b8++;
    if (g_415950 != 0) {
        side_setReady();
        scene_change(scene_CharaSelectExit, arg);
    }
}
