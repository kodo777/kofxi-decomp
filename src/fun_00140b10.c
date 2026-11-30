#include "symbols.h"

extern int com_getScriptWaitFrames(int a);
extern void com_replayPreviousOp(int a, char *b, int c);

/* com_startWaitOp 0x140B10, 240 bytes */
/* desc: Script op setup that loads the wait length from com_getScriptWaitFrames and keeps replaying the previous action op during
 * the wait. */
void com_startWaitOp(int a, char *b)
{
    int r;
    if (*(int *)(b + 0x220) != 0) {
        *(int *)(b + 0x214) = 1;
    }
    if (*(int *)(b + 0x214) != 0) {
        r = com_getScriptWaitFrames(a);
        if (*(int *)(b + 0x238) & 0x10000) {
            *(short *)(b + 0x20c) = r - *(short *)(b + 0x22a);
            *(short *)(b + 0x22a) = *(short *)(b + 0x22a) - (short)r;
            if (*(short *)(b + 0x22a) < 0) {
                *(short *)(b + 0x22a) = 0;
            }
            if (*(short *)(b + 0x22a) == 0) {
                *(int *)(b + 0x238) = 0;
            } else {
                *(int *)(b + 0x238) = *(int *)(b + 0x238) & 0x10000;
            }
        } else {
            *(short *)(b + 0x20c) = r;
            *(int *)(b + 0x238) = 0;
        }
        *(int *)(b + 0x214) = 0;
        *(int *)(b + 0x218) = 1;
        *(int *)(b + 0x220) = 0;
    }
    if (*(short *)(b + 0x20c) >= 0) {
        com_replayPreviousOp(a, b, 0);
    } else {
        *(short *)(b + 0x20c) = 0;
    }
}
