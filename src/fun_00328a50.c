#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00328a50 0x328A50, 176 bytes */
int FUN_00328a50(unsigned short *a, short *b)
{
    unsigned short x = a[0];
    unsigned short y = a[1];

    switch (b[110]) {
    case 1:
        switch (x) {
        case 0:
            FUN_0014e3f0((y & 0xFF) | 0x400, 0);
            break;
        case 1:
            FUN_0014e3f0((y & 0xFF) | 0x600, 0);
            break;
        }
        break;
    default:
        switch (x) {
        case 0:
            FUN_0014e3f0((y & 0xFF) | 0x400, 0);
            break;
        case 1:
            FUN_0014e3f0((y & 0xFF) | 0x100, 0);
            break;
        }
        break;
    }
    return 2;
}
