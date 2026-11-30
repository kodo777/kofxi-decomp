#include "symbols.h"

/* actor_beginStateEntry 0x16B500, 512 bytes */
/* desc: Common start of the state entry handlers: turns around if requested, sets follow-up values and clears transient flags. */
void actor_beginStateEntry(char *a)
{
    if (*(unsigned *)(a + 0x48c) & 1)
        actor_turnAround(a);
    if (*(unsigned *)(a + 0x494) & 1) {
        switch ((*(unsigned *)(a + 0x538) & 0xf0000) >> 16) {
        case 5:
            *(short *)(a + 0x39a) = 2;
            *(short *)(a + 0x39c) = 9;
            *(short *)(a + 0x502) = 3;
            break;
        case 8:
            *(short *)(a + 0x39a) = 2;
            *(short *)(a + 0x39c) = 9;
            *(short *)(a + 0x502) = 3;
            break;
        case 0:
            *(short *)(a + 0x39a) = 2;
            *(short *)(a + 0x39c) = 6;
            *(short *)(a + 0x502) = 3;
            break;
        case 1: case 2: case 3: case 4: case 6: case 7:
            break;
        }
    }
    switch (*(unsigned short *)(a + 0xee)) {
    case 40: case 44: case 48: case 52: case 41: case 45:
    case 49: case 53: case 42: case 46: case 50: case 54:
        if (*(unsigned *)(a + 0x494) & 0x400) {
            *(short *)(a + 0x39a) = 0;
            *(short *)(a + 0x39c) = 6;
            *(short *)(a + 0x502) = 3;
        }
        break;
    case 77:
        *(short *)(a + 0x39a) = 2;
        *(short *)(a + 0x39c) = 9;
        *(short *)(a + 0x502) = 0;
        break;
    }
    *(unsigned *)(a + 0x494) &= 0xfdfff010;
    *(unsigned *)(a + 0x490) &= 0xfffffc00;
    if (!(*(unsigned *)(a + 0x494) & 0x800000)) {
        *(unsigned *)(a + 0x494) &= 0xfeffffff;
    }
    *(short *)(a + 0x4fe) = 0;
}
