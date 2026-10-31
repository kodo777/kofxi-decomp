/* NON-MATCHING best attempt: best 98.3%: code identical, only reloc names differ (@7 vs D_003D0A00). Data layout blocks it: tbl is 0x3D0A00-0x3D0A14 and a widely used global D_003D0A18 (refs in game_163e00/305090/30d830/320900...) sits at +0x18, so a 16-aligned range must be 0x3D0A00-0x3D0A20 and the unit must define D_003D0A18 (u64 0x0000000101DC7010). Defined after the function it is emitted in order but CW puts each .data object in its own 16-aligned section -> lands at 0x3D0A20, not 0x3D0A18 (defined before: lands at 0x3D0A00). Needs tooling: allow an 8-aligned range end 0x3D0A18 in fn.py start, or merge the unit's .data pieces; consider fn.py block */
#include "symbols.h"

/* FUN_0031ff10 0x31FF10, 128 bytes */
int FUN_0031ff10(int x)
{
    int r = 0;
    int tbl[5] = { 0, 2, 1, 4, 3 };
    int i = 0;
    int *p = tbl;
    do {
        if (x == *p) {
            r = i;
            break;
        }
        i++;
        p++;
    } while (i < 5);
    return r;
}

/* start of the data blob at 0x3D0A18 (shared .data range 0x3D0A00-0x3D0A20) */
unsigned long long D_003D0A18 = 0x0000000101DC7010ULL;
