/* NON-MATCHING best attempt: best 80.9%: reg alloc differs (target b0 in a3/b1 in a2, reloads b0 into a0 before loop, i shares a3); tried int/uchar i, volatile globals, temp k, compound &= */
#include "symbols.h"

extern unsigned char g_4159a8[];
extern unsigned char g_4159b0;
extern unsigned char g_4159b1;
extern unsigned char g_4159b8;
extern int g_415950;
extern void FUN_00131100(int);

/* FUN_00130fa0 0x130FA0, 352 bytes */
void FUN_00130fa0(int arg)
{
    int i;

    unsigned char k;

    i = g_4159b0 & 0x7f;
    g_4159b0 = i;
    g_4159b1 &= 0x7f;
    if (g_4159b8 & 1) {
        k = g_4159b0;
        for (i = 0; i < 3; i++) {
            if (g_4159a8[i] == 0xff) {
                g_4159a8[i] = 0;
                g_4159a8[k] = 0xff;
                g_4159b0 = i | 0x80;
                break;
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (g_4159a8[i] == 0xff) {
                g_4159a8[i] = 1;
                g_4159a8[g_4159b1] = 0xff;
                g_4159b1 = i | 0x80;
                break;
            }
        }
    }
    g_4159b8++;
    if (g_415950 != 0) {
        side_setReady();
        scene_change(FUN_00131100, arg);
    }
}
