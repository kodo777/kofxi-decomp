#include "symbols.h"

extern unsigned char g_415508;
extern unsigned char g_415510[];

/* FUN_0012f960 0x12F960, 96 bytes */
void FUN_0012f960(void)
{
    int i, j;
    unsigned char *row, *p;
    i = 0;
    row = g_415510;
    do {
        j = 0;
        p = row;
        do {
            p[0] = 0;
            j++;
            p[1] = 0;
            p += 2;
        } while (j < 11);
        i++;
        row += 22;
    } while (i < 6);
    g_415598 = 0;
    g_415508 = 0;
}
