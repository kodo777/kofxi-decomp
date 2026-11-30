#include "symbols.h"
#include "divcheck.h"

extern int pad_getSlotHistoryInput(int a, int b, int c);

/* FUN_001682e0 0x1682E0, 320 bytes */
int FUN_001682e0(int a, unsigned short mask, int div, int all)
{
    int count = 0;
    int i;
    int sum = 0;
    int limit = 60 / div;

    for (i = 0; i < 64; i++) {
        unsigned short bits = FUN_00168280((unsigned short)pad_getSlotHistoryInput(a, 2, i));
        int hit;
        sum += (unsigned short)pad_getSlotHistoryInput(a, 6, i);
        hit = 0;
        if (all) {
            if (mask == (mask & bits))
                hit = 1;
        } else {
            if (mask & bits)
                hit = 1;
        }
        if (count >= 4)
            return 1;
        if (hit) {
            if (limit - sum < 0)
                return 0;
            count++;
            sum = 0;
        }
    }
    return 0;
}
