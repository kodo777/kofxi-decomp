#include "symbols.h"

/* FUN_00151af0 0x151AF0, 448 bytes */
short FUN_00151af0(int idx, int sel)
{
    float a = g_9bdb3c;
    float b = g_9bdb3e;
    short x = (short)((((float)g_9bdb20 - a) / a) * ((float)g_92f108 - (float)g_92f108 * g_92f130[idx][0]));
    short y = (short)((((float)g_9bdb22.v - b) / b) * ((float)g_92f10a - (float)g_92f10a * g_92f134[idx][0]));
    if (sel) return y;
    return x;
}
