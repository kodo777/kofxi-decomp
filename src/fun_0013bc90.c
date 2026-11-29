#include "symbols.h"

/* desc: Resets the script timers, flags and input fields after a new computer-player script is selected. */
void com_resetScriptState(char *p) {
    *(short *)(p + 0x244) = *(short *)(p + 0x242);
    *(short *)(p + 0x242) = 0;
    *(char *)(p + 0x211) = 0;
    *(short *)(p + 0x226) = 0;
    *(int *)(p + 0x238) = 0;
    *(short *)(p + 0x234) = 0;
    *(int *)(p + 0x214) = 1;
    *(short *)(p + 0x22c) = 0;
    *(short *)(p + 0x24c) = 0;
    *(int *)(p + 0x23c) &= 0xFFFDFFFF;
    *(short *)(p + 0x228) = 0;
    *(short *)(p + 0x22a) = 0;
    *(short *)(p + 0x248) = 0;
    *(short *)(p + 0x24a) = 0;
    *(char *)(p + 0x25f) = 0;
    *(char *)(p + 0x260) = 0;
}
