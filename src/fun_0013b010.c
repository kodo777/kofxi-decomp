/* FUN_0013b010 0x13B010: the unit owns its tbl[48] template (.data 0x35DC90-0x35DCC0). b is an int (callers pass 256). */
#include "symbols.h"

typedef struct { unsigned char b[12]; } Flags;

int FUN_0013b010(unsigned char a, int b)
{
    int r;
    int found = 0;
    unsigned char tbl[48] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
        4, 5, 6, 7, 8, 0, 1, 2, 3, 9, 10, 11,
        8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7,
        0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3
    };
    Flags fl = { 0 };
    int i, j;

    r = (unsigned char)b;
    if (g_gameMode == 13) {
        return b;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            unsigned char *e = ((unsigned char *)g_sides) + i * 0x248 + j * 0x20;
            unsigned char k = e[0x151];
            if (e[0x150] == a && k == r) {
                found = 1;
                fl.b[k] = 1;
            } else if (e[0x150] == a) {
                fl.b[k] = 1;
            }
        }
    }
    if (found) {
        for (i = 0; i < 12; i++) {
            unsigned char x = tbl[36 + i];
            if (fl.b[x] == 0) {
                r = x;
                break;
            }
        }
    }
    return r;
}
