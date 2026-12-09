#include "symbols.h"
extern int com_isScriptOpInGroup(int a, int i);

extern int com_getScriptOpIndex(int a, int i);

/* com_getScriptOpMoveDirection 0x13E0F0, 128 bytes */
/* desc: Maps a group-2 script opcode to a movement direction 0 or 1, or 2 when the byte is not in that group. */
int com_getScriptOpMoveDirection(int a)
{
    if (com_isScriptOpInGroup(a, 2)) {
        int q = com_getScriptOpIndex(a, 2) / 5;
        if (q == 1 || q == 3) {
            return 1;
        }
        return 0;
    }
    return 2;
}
