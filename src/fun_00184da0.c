#include "symbols.h"
#include "scene.h"

extern int side_setH12(unsigned int a, unsigned short v);
extern unsigned short side_getH12(int a);

/* desc: Moves the side's h12 flag bits to their follow-on bits or clears them, and resets flags0c. */
void side_ageH12Flags(int *arg0)
{
    unsigned short v;
    unsigned char *p = (unsigned char *)arg0[4];
    unsigned int m = (*p & 0xc) >> 2;
    v = side_getH12(*p);

    if (v & 0x10) {
        v &= 0xffcb;
        side_setH12(*p, v);
    }
    if (v & 8) {
        v &= 0xfff7;
        v |= 0x20;
        side_setH12(*p, v);
    }
    if (v & 0x100) {
        v &= 0xfcbf;
        side_setH12(*p, v);
    }
    if (v & 0x80) {
        v &= 0xff7f;
        v |= 0x200;
        side_setH12(*p, v);
    }
    if (v & 0x1000) {
        v &= 0xcbff;
        side_setH12(*p, v);
    }
    if (v & 0x800) {
        v &= 0xf7ff;
        v |= 0x2000;
        side_setH12(*p, v);
    }
    *(unsigned int *)((char *)&g_sides[0].flags0c + m * 0x248) = 0;
}
