#include "symbols.h"

extern void gfx_drawUiPart(char *, int, int);
extern char D_3D3158[];
extern char D_3D3164[];
extern char D_3D32E4[];
extern char D_3D30B0[];

/* practice_drawInputIcon 0x33C200, 464 bytes */
/* desc: Draws the UI icon for one input code (direction or button bits) at the given position. */
void practice_drawInputIcon(unsigned int a, int b, int c, int d)
{
    unsigned int lo = a & 0xff;
    unsigned int f = a & 0xffff;
    unsigned int x;
    unsigned short i;
    if (lo != 0 && (f & 0x3f00)) {
        gfx_drawUiPart(D_3D3158, b, c);
        return;
    }
    if (lo != 0) {
        x = f & 1;
        if (x && (f & 8)) i = 1;
        else if ((f & 2) && (f & 8)) i = 3;
        else if ((f & 2) && (f & 4)) i = 5;
        else if (x && (f & 4)) i = 7;
        else if (x) i = 0;
        else {
            if (f & 8) i = 2;
            else if (f & 2) i = 4;
            else if (f & 4) i = 6;
            else i = 15;
        }
        gfx_drawUiPart(D_3D30B0 + i * 12, b, c);
    } else {
        unsigned int m = f & 0x3f00;
        if (m != 0) {
            switch (m) {
            case 0x100: i = 9; break;
            case 0x200: i = 11; break;
            case 0x400: i = 8; break;
            case 0x800: i = 10; break;
            case 0x1000: i = 13; break;
            case 0x2000: i = 12; break;
            default: i = 14; break;
            }
            gfx_drawUiPart(D_3D30B0 + i * 12, b, c);
        } else if (d == 0) {
            gfx_drawUiPart(D_3D3164, b, c);
        } else {
            gfx_drawUiPart(D_3D32E4, b, c);
        }
    }
}
