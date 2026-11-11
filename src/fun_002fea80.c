#include "symbols.h"

/* FUN_002fea80 0x2FEA80, 400 bytes */
int FUN_002fea80(void)
{
    int info[31];
    int cnt;
    unsigned a = 0;
    int b = 0;
    int c = 0;

    FUN_0011f028(0, 0, s_4030e0, 0, 1, (char *)info);
    FUN_0011ed18(0, 0, &cnt);
    if (cnt > 0) {
        if (info[4] == 0x295B8) {
            c++;
        }
        b++;
        a += (unsigned)(info[4] + 1023) >> 10;
    }
    FUN_0011f028(0, 0, s_403110, 0, 1, (char *)info);
    FUN_0011ed18(0, 0, &cnt);
    if (cnt > 0) {
        if (info[4] == 964) {
            c++;
        }
        b++;
        a += (unsigned)(info[4] + 1023) >> 10;
    }
    FUN_0011f028(0, 0, s_403130, 0, 1, (char *)info);
    FUN_0011ed18(0, 0, &cnt);
    if (cnt > 0) {
        if (info[4] == 0xC5F8) {
            c++;
        }
        b++;
        a += (unsigned)(info[4] + 1023) >> 10;
    }
    if (b > 2) {
        a += 2;
    } else if (b != 0) {
        a += 1;
    }
    return (c == 3) ? -1 : a;
}
