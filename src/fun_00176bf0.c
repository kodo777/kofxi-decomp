#include "symbols.h"

extern short g_3637f0;

/* FUN_00176bf0 0x176BF0, 192 bytes */
void FUN_00176bf0(char *a, int b)
{
    char *p = a + b;
    int i = 0;
    int j = 0;
    int c;
    do {
        c = *p;
        if (c == 21) {
            short v = *(short *)(p + 2) - 1;
            p += 4;
            *(short *)((char *)g_9ba7b0 + i) = v;
            i += 4;
        } else if (c == 24) {
            short v = *(short *)(p + 2) - 1;
            p += 4;
            *(short *)((char *)g_9ba7b0 + j + 2) = v;
            j += 4;
        } else if (c == 9 || c == 28) {
            p += 2;
        } else {
            p += 4;
        }
    } while (c != 11);
    g_3637f0 = 0;
    g_3637f8 = 0;
}
