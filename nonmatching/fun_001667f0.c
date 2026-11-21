/* NON-MATCHING best attempt: best 98.5%: fixed b0b bnezl by merging 'g_gameMode == 7 && b0b == 0 ...' into one && with else return 1 (93.8->96.1%); fixed d&2 sltu/xori booleanize by 'if (d&2) { if (x281&0x20) return 0; } else { c&0x7800 check + switch2 } return 1;' (->98.5%). Left: 'if (!(c & 0x7800)) return 0;' inside the else compiles to bnezl-to-switch + b end/move zero (4 bytes long); target beqzl end, move v0,zero. Next try: 'if (c & 0x7800) { switch } else return 0;' or return-0 placement variants */
#include "symbols.h"
#include "challenge.h"

extern unsigned char FUN_00164b90(unsigned short, unsigned char, unsigned short);

/* FUN_001667f0 0x1667F0, 944 bytes */
int FUN_001667f0(char *a, unsigned short b, unsigned short c, unsigned char d)
{
    unsigned char k = FUN_00164b90(*(unsigned short *)(a + 0xea), *(unsigned char *)(a + 0xf7), b) & 0xf0;
    if (g_gameMode == 7) {
        if ((((*(unsigned int *)(a + 0xdc)) & 0xc) >> 2) == g_9e9720) {
            *(unsigned int *)(a + 0x49c) |= g_challenge.b44;
            if (g_challenge.b0b != 0) {
                *(unsigned int *)(a + 0x49c) &= ~1;
            }
        }
    }
    switch (k) {
    case 0:
        if (*(unsigned int *)(a + 0x49c) & 1) {
            if (g_gameMode == 7 && g_challenge.b0b == 0) {
                if (b != 0 && b != 4 && b != 6) return 1;
            } else {
                return 1;
            }
        }
        break;
    case 0x10:
        if (*(unsigned int *)(a + 0x49c) & 2) return 1;
        break;
    case 0x20:
        if (*(unsigned int *)(a + 0x49c) & 4) {
            if (g_gameMode == 7 && g_challenge.b0b == 0 && g_challenge.b00 == 1 && *(unsigned char *)(a + 0x3df) != 0) {
                if (b != 0xb0 && b != 0x5e && b != 0xb1 && b != 0x61) return 1;
            } else {
                return 1;
            }
        }
        break;
    case 0x30:
        if (*(unsigned int *)(a + 0x49c) & 8) return 1;
        break;
    case 0x40:
        if (*(unsigned int *)(a + 0x49c) & 0x10) return 1;
        break;
    case 0x50:
        if (*(unsigned int *)(a + 0x49c) & 0x20) return 1;
        break;
    case 0x60:
        if (*(unsigned int *)(a + 0x49c) & 0x40) return 1;
        break;
    }
    if (d & 2) {
        if (*(unsigned char *)(a + 0x281) & 0x20) return 0;
    } else {
        if (!(c & 0x7800)) return 0;
        switch (k) {
        case 0: if (*(unsigned char *)(a + 0x282) & 1) return 0; break;
        case 0x10: if (*(unsigned char *)(a + 0x282) & 2) return 0; break;
        case 0x20: if (*(unsigned char *)(a + 0x282) & 4) return 0; break;
        case 0x30: if (*(unsigned char *)(a + 0x282) & 8) return 0; break;
        case 0x40: if (*(unsigned char *)(a + 0x282) & 0x10) return 0; break;
        case 0x50: if (*(unsigned char *)(a + 0x282) & 0x20) return 0; break;
        case 0x60: if (*(unsigned char *)(a + 0x282) & 0x40) return 0; break;
        case 0x70: if (*(unsigned char *)(a + 0x282) & 0x80) return 0; break;
        }
    }
    return 1;
}
