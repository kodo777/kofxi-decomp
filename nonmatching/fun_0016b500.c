/* NON-MATCHING best attempt: best n/a: C written (9-entry switch on (w538&0xf0000)>>16, id compare chain) but unbuildable: 36-byte jump table at 0x3dd460 is followed by string/data at 0x3dd488, CW pads table to 48 so rodata range collides (D_003DD488 undefined); needs infra support, see MATCHING-TIPS rodata */
#include "symbols.h"

extern void FUN_0018b580(char *);

/* FUN_0016b500 0x16B500, 512 bytes */
void FUN_0016b500(char *a)
{
    unsigned short id;
    if (*(unsigned *)(a + 0x48c) & 1)
        FUN_0018b580(a);
    if (*(unsigned *)(a + 0x494) & 1) {
        switch ((*(unsigned *)(a + 0x538) & 0xf0000) >> 16) {
        case 0:
            *(short *)(a + 0x39a) = 2;
            *(short *)(a + 0x39c) = 6;
            *(short *)(a + 0x502) = 3;
            break;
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
        }
    }
    id = *(unsigned short *)(a + 0xee);
    if (id == 77) {
        *(short *)(a + 0x39a) = 2;
        *(short *)(a + 0x39c) = 9;
        *(short *)(a + 0x502) = 0;
    } else if (id == 54 || id == 50 || id == 46 || id == 42 || id == 53 || id == 49
               || id == 45 || id == 41 || id == 52 || id == 48 || id == 44 || id == 40) {
        if (*(unsigned *)(a + 0x494) & 0x400) {
            *(short *)(a + 0x39a) = 0;
            *(short *)(a + 0x39c) = 6;
            *(short *)(a + 0x502) = 3;
        }
    }
    *(unsigned *)(a + 0x494) &= 0xfdfff010;
    *(unsigned *)(a + 0x490) &= 0xfffffc00;
    if (!(*(unsigned *)(a + 0x494) & 0x800000)) {
        *(unsigned *)(a + 0x494) &= 0xfeffffff;
    }
    *(short *)(a + 0x4fe) = 0;
}
