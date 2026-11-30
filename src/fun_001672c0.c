#include "symbols.h"
extern int FUN_00167380(int a, void *b, int c, int d);

extern unsigned short *file_getGamePlayPack5Entry5(void);

/* pad_checkSlotMotion 0x1672C0, 192 bytes */
/* desc: Tests a motion command from the game-play pack against the slot's input history, caching the result. */
int pad_checkSlotMotion(int arg0, int arg1)
{
    unsigned short *p;
    int f;
    int r;

    p = file_getGamePlayPack5Entry5();
    if (p == 0) {
        r = 0;
    } else if (*p <= arg1) {
        r = 0;
    } else {
        f = pad_markCommandChecked(arg1);
        if (f & 1) {
            r = f & 2;
        } else if (FUN_00167380(arg0, (char *)p + (unsigned short)((unsigned int)p[arg1 + 1] >> 1) * 2, 0, 0) != 0) {
            pad_markCommandMatched(arg1);
            r = 1;
        } else {
            r = 0;
        }
    }
    return r;
}
