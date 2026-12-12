/* NON-MATCHING best attempt: best 94.3%: 'i = 0;' as the first statement (before the 0xF2 store) plus 'for (; i < 13; i++)' fixed c=a1, li 3=v1, i=a3 and the slti temp v1 (was at) (91.6 -> 93.7 -> 94.3); '<= 12' made the compare use at. Left: b and the loop pointer swapped (ours b=a1/ptr=a2, target b=a2/ptr=a1), so by the colouring rule ptr must be created after b but ours creates b last (ptr is probably coalesced with the copy of b); also 'move a3,zero' is scheduled before 'addiu b' in ours, after it in target; and the remainder addu operand order. Next: move b's assignment earlier (before the stores, right after i=0, or b first then i), static inline helper taking b for the loop + tail stores, opt_common_subs off, then permuter */
#include "symbols.h"

/* FUN_00141b90 0x141B90, 224 bytes */
void FUN_00141b90(char *p)
{
    unsigned short c = 0xFFFF;
    char *b;
    int i;

    i = 0;
    *(unsigned short *)(p + 0xF2) = c;
    *(char *)(p + 0x438) = 3;
    *(int *)(p + 0x3F8) = 0;
    *(int *)(p + 0x3FC) = 0;
    *(short *)(p + 0x42E) = 0;
    *(short *)(p + 0x430) = 0;
    *(short *)(p + 0x432) = 0;
    *(short *)(p + 0x434) = 0;
    *(short *)(p + 0x436) = 0;
    b = p + 0x3F0;
    for (; i < 13; i++) {
        ((short *)b)[i + 18] = 0;
    }
    *(int *)(b + 0x20) = 0;
    *(short *)(b + 0x7C) = 0;
    *(short *)(b + 0x4C) = 0;
    *(short *)(b + 0x4E) = 0;
    *(short *)(b + 0x50) = 0;
    *(short *)(b + 0x52) = 0;
    *(short *)(b + 0x54) = 0;
    *(short *)(b + 0x56) = 0;
    *(short *)(b + 0x58) = 0;
    *(short *)(b + 0x5A) = 0;
    *(short *)(b + 0x5C) = 0;
    *(short *)(b + 0x5E) = 0;
    *(short *)(b + 0x60) = 0;
    *(short *)(b + 0x62) = 0;
    *(short *)(b + 0x64) = 0;
    *(short *)(b + 0x66) = 0;
    *(short *)(b + 0x68) = 0;
    *(short *)(b + 0x6A) = 0;
    *(short *)(b + 0x6C) = 0;
    *(short *)(b + 0x6E) = 0;
    *(short *)(b + 0x70) = 0;
    *(short *)(b + 0x72) = 0;
    *(short *)(b + 0x74) = 0;
    *(short *)(b + 0x76) = 0;
    *(short *)(b + 0x78) = 0;
    *(short *)(b + 0x7A) = 0;
}

