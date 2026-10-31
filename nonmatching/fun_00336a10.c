/* NON-MATCHING best attempt: best 88.0%: target hoists lui+lhu of g_9bea24/g_9bea30 into the beqz delay slot after the 0xF0 test; ours emits nop and loads later. Tried locals before/after test, else form, inline loads */
#include "symbols.h"

/* FUN_00336a10 0x336A10, 224 bytes */
int FUN_00336a10(unsigned short mask, char sides)
{
    if (sides & 1) {
        unsigned short a = g_9bea20;
        unsigned short b;
        if (a & 0xF0) {
            return 0;
        } else {
            b = g_9bea24;
            if ((b & mask) && !(a & mask)) {
                g_9bea22 &= mask ^ 0xFFFF;
                return 1;
            }
        }
    }
    if (sides & 2) {
        unsigned short a = g_9bea2c;
        unsigned short b;
        if (a & 0xF0) {
            return 0;
        } else {
            b = g_9bea30;
            if ((b & mask) && !(a & mask)) {
                return 1;
            }
        }
    }
    return 0;
}
