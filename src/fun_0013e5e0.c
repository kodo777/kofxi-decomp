#include "symbols.h"

extern char *side_getPointActor(int p);

/* com_getOpponentMoveId 0x13E5E0, 192 bytes */
/* desc: Returns the opponent's current move id, with special cases and a height-range filter. */
int com_getOpponentMoveId(char *a)
{
    char *o;
    int r;
    int c;

    o = side_getPointActor(*(int *)(a + 220));
    if (o != 0) {
        if (*(unsigned int *)(a + 568) & 0x20) {
            c = *(unsigned char *)(a + 516);
            if (c >= 160 && c < 170) {
                r = c + 80;
            } else if (c == 21) {
                r = 253;
            } else {
                r = *(unsigned char *)(o + 516);
            }
        } else {
            r = *(unsigned char *)(o + 516);
            c = com_isTargetInHeightRange(a);
            if (c == 0 && !(*(unsigned int *)(o + 1172) & 1)) {
                *(int *)(a + 520) = 0;
                return c;
            }
        }
        return r & 0xff;
    }
}
