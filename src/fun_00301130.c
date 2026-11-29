#include "symbols.h"

#define P ((long long *)g_1c0a458)
#define W ((int *)g_1c0a458)

/* menu_queueMessageTile 0x301130, 448 bytes */
/* desc: Appends the GS packet for one 32x32 message image tile at the given position and texture slot. */
void menu_queueMessageTile(int a, int b, int c)
{
    P[0] = 0x1000000000000004LL;
    P[1] = 14;
    P[2] = 0;
    P[3] = 63;
    P[4] = 0x2007D00D55310000LL | (unsigned int)(c * 8 + 0x3480);
    P[5] = 6;
    P[6] = 0;
    P[7] = 20;
    P[8] = 5;
    P[9] = 8;
    P[10] = 0x40AB400000008001LL;
    P[11] = 0x5353;
    W[24] = 0;
    W[25] = 0;
    W[26] = 0;
    W[27] = 0;
    W[28] = a * 16 + 0x6C00;
    W[29] = b * 16 + 0x7200;
    W[30] = -22477;
    W[31] = 0;
    W[32] = 512;
    W[33] = 512;
    W[34] = 0;
    W[35] = 0;
    W[36] = (a + 32) * 16 + 0x6C00;
    W[37] = (b + 32) * 16 + 0x7200;
    W[38] = -22477;
    W[39] = 0;
    g_1c0a458 = g_1c0a458 + 160;
}
