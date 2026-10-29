/* NON-MATCHING best attempt: local const char tbl[48] template at 0x35dc90 (data0 region, not rodata): body shape matches with a real initialiser (82%), but compiler emits its own @8 template and --rodata at 0x35dc90 breaks splat segment order (rodata0 at 0x2D4800 precedes). Needs splat support for owned data inside data0. */
#include "symbols.h"

typedef struct { unsigned char b[12]; } Flags;
typedef struct { signed char x, y; } Pair;
extern Pair g_35dc90[];

unsigned char FUN_0013b010(unsigned char a, unsigned char b)
{
    int found = 0;
    signed char tbl[48] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
        4, 5, 6, 7, 8, 0, 1, 2, 3, 9, 10, 11,
        8, 9, 10, 11, 0, 1, 2, 3, 4, 5, 6, 7,
        0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3
    };
    Flags fl = { 0 };
    int i, j;

    if (g_gameMode == 13) {
        return b;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            unsigned char *e = ((unsigned char *)g_sides) + i * 0x248 + j * 0x20;
            if (e[0x150] == a && e[0x151] == b) {
                found = 1;
                fl.b[e[0x151]] = 1;
            } else if (e[0x150] == a) {
                fl.b[e[0x151]] = 1;
            }
        }
    }
    if (found) {
        for (i = 0; i < 12; i++) {
            if (fl.b[(unsigned char)((signed char *)tbl)[36 + i]] == 0) {
                return (unsigned char)((signed char *)tbl)[36 + i];
            }
        }
    }
    return b;
}
