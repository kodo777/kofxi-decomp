#include "symbols.h"

/* menu_isButtonPressedNoDir 0x336A10, 224 bytes */
/* desc: Tests for a button press in the mask on the selected pads, refusing while a direction is held. */
int menu_isButtonPressedNoDir(unsigned short mask, char sides)
{
    if (sides & 1) {
        unsigned short b = g_9bea24;
        unsigned short a = g_9bea20;
        if (a & 0xF0) {
            return 0;
        }
        if ((b & mask) && !(a & mask)) {
            g_9bea22 &= mask ^ 0xFFFF;
            return 1;
        }
    }
    if (sides & 2) {
        unsigned short b = g_9bea30;
        unsigned short a = g_9bea2c;
        if (a & 0xF0) {
            return 0;
        }
        if ((b & mask) && !(a & mask)) {
            return 1;
        }
    }
    return 0;
}
