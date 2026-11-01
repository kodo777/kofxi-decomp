#include "symbols.h"

extern int g_frameA;
extern unsigned int g_frameB;

/* FUN_0020a510 0x20A510, 336 bytes */
void FUN_0020a510(unsigned int mode, int a1, int a2, int *o1, int *o2, int *o3)
{
    int g;
    unsigned int m;
    *o1 = 0;
    *o2 = 0;
    *o3 = a2;
    g = g_frameA;
    if (g >= 0) {
        a1 = g - a1 * 5;
    } else {
        a1 = -g;
    }
    if (a1 < 0) {
        a1 = 0;
    }
    a1 = a1 * (a1 + 1);
    switch (mode) {
    case 1:
        *o2 = -a1;
        break;
    case 2:
        *o2 = a1;
        break;
    case 3:
        *o1 = -a1;
        break;
    case 4:
        *o1 = a1;
        break;
    case 5:
        if (g >= 0) {
            *o3 = ((40 - g) * a2) / 40;
        } else {
            *o3 = ((g + 40) * a2) / 40;
        }
        break;
    case 6:
        if (g != 0) {
            *o3 = 0;
        } else {
            m = g_frameB % 96;
            if (m < 32) {
                *o3 = 0;
            } else if (m < 64) {
                *o3 = a2;
            } else {
                *o3 = (a2 * (96 - m)) >> 5;
            }
        }
        break;
    }
}
