#include "symbols.h"

typedef struct {
    char pad0[0xC];
    int fC;
    char pad10[0x4EB];
    unsigned char f4FB, f4FC, f4FD, f4FE, f4FF, f500, f501;
} S205D60;
extern S205D60 *g_1c09bf8; /* 0x1C09BF8 */

/* FUN_00205d60 0x205D60, 320 bytes */
void FUN_00205d60(unsigned char a, unsigned char b)
{
    int same = 0;
    unsigned char o = g_1c09bf8->f500;
    if (a == o && b == g_1c09bf8->f501) {
        same = 1;
    }
    if (g_1c09bf8->fC != 0) {
        g_1c09bf8->f4FB = 0;
        g_1c09bf8->f4FD = 14;
        if (g_1c09bf8->f501 < b) {
            g_1c09bf8->f4FC = g_1c09bf8->f501;
            g_1c09bf8->f4FE = b;
        } else {
            g_1c09bf8->f4FC = b;
            g_1c09bf8->f4FE = g_1c09bf8->f501;
        }
    } else if (same) {
        unsigned char t;
        g_1c09bf8->f4FD = o;
        g_1c09bf8->f4FB = o;
        t = g_1c09bf8->f501;
        g_1c09bf8->f4FE = t;
        g_1c09bf8->f4FC = t;
    } else {
    if (g_1c09bf8->f500 < a) {
        g_1c09bf8->f4FB = g_1c09bf8->f500;
        g_1c09bf8->f4FD = a;
    } else {
        g_1c09bf8->f4FB = a;
        g_1c09bf8->f4FD = g_1c09bf8->f500;
    }
    if (g_1c09bf8->f501 < b) {
        g_1c09bf8->f4FC = g_1c09bf8->f501;
        g_1c09bf8->f4FE = b;
    } else {
        g_1c09bf8->f4FC = b;
        g_1c09bf8->f4FE = g_1c09bf8->f501;
    }
    }
}
