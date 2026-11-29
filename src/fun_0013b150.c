#include "symbols.h"

/* menu_colorFromButtons 0x13B150, 160 bytes */
/* desc: maps pad button bits plus modifier bits to an index 0..13; used by character and leader select */
unsigned char menu_colorFromButtons(unsigned short arg0)
{
    int a1 = 0;
    int a0 = 0;

    if (arg0 & 0x1000) {
        a1 = 4;
    } else if (arg0 & 0x2000) {
        a1 = 8;
    }
    if (arg0 & 0x100) {
        a0 = a1;
    } else if (arg0 & 0x200) {
        a0 = a1 + 1;
    } else if (arg0 & 0x400) {
        a0 = a1 + 2;
    } else if (arg0 & 0x800) {
        a0 = a1 + 3;
    } else if (arg0 & 0x4000) {
        a0 = 12;
    } else if (arg0 & 0x8000) {
        a0 = 13;
    }
    return a0;
}
