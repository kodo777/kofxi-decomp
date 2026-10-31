#include "symbols.h"

typedef struct {
    char pad0[8];
    int f8;
    int fC;
    char pad10[0xC];
    int f1C;
    char pad20[0x45];
    unsigned char f65;
    char pad66[0x493];
    unsigned char f4F9, f4FA, f4FB, f4FC, f4FD, f4FE, f4FF, f500, f501;
} S205C80;
extern S205C80 *g_1c09bf8; /* 0x1C09BF8 */
extern unsigned char D_3998A0[]; /* 0x3998A0 */

/* FUN_00205c80 0x205C80, 224 bytes */
void FUN_00205c80(int a, unsigned char b, char c, char d)
{
    g_1c09bf8->f4F9 = D_3998A0[a & 0xFF];
    g_1c09bf8->f4FA = (g_1c09bf8->f1C != 0) ? g_1c09bf8->f65 : b;
    g_1c09bf8->f4FD = c;
    g_1c09bf8->f4FB = c;
    g_1c09bf8->f500 = c;
    g_1c09bf8->f4FE = d;
    g_1c09bf8->f4FC = d;
    g_1c09bf8->f501 = d;
    g_1c09bf8->f4FF = (g_1c09bf8->f1C != 0);
    if (g_1c09bf8->fC != 0) {
        g_1c09bf8->f4FB = 0;
        g_1c09bf8->f4FD = 14;
    }
    g_1c09bf8->f8 = 1;
}
