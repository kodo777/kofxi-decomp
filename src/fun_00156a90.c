#include "symbols.h"

extern unsigned short side_getH12ByActor(int a);
extern unsigned short side_getH12(int a);
extern void side_setH12(int a, unsigned short v);

/* side_setH12FlagByIndex 0x156A90, 336 bytes */
/* desc: Sets or clears the side's h12 flag bits selected by an index from 0 to 3. */
void side_setH12FlagByIndex(int a, signed char n)
{
    switch (n) {
    case 0:
        side_setH12ByActor(a, side_getH12ByActor(a) | 8);
        side_setH12(a, side_getH12(a) | 4);
        break;
    case 1:
        side_setH12ByActor(a, side_getH12ByActor(a) | 0x10);
        side_setH12(a, side_getH12(a) & 0xfffb);
        break;
    case 2:
        side_setH12ByActor(a, side_getH12ByActor(a) | 0x80);
        side_setH12(a, side_getH12(a) | 0x80);
        break;
    case 3:
        side_setH12ByActor(a, side_getH12ByActor(a) | 0x100);
        side_setH12(a, side_getH12(a) | 0x100);
        break;
    }
}
