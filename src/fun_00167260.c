#include "symbols.h"

/* pad_checkSlotCommand 0x167260, 96 bytes */
/* desc: Tests an input code for a pad slot: codes below 35 are direction conditions, higher ones are motion commands. */
int pad_checkSlotCommand(int a, int b, unsigned short c)
{
    int t = b & 0xffff;
    int f = 0;
    if (t < 35) {
        if (c & 0x100) {
            f = 1;
        }
        if (pad_checkSlotDirCode(a, b & 0xff, f) != 0) {
            return 1;
        }
        return 0;
    }
    return pad_checkSlotMotion(a, t - 35) != 0;
}
