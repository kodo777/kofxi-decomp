/* NON-MATCHING best attempt: best 99.6% (was 96.9%): #pragma opt_propagation off (as neighbour 0x3392E0) + 'if (*s) { y -= 16; do { c = conv(*s); x = drawChar(x, y, c); s++; } while (*s); }' gives the hoisted addiu -16 and all nops, same size. Left: only s0/s1 swapped (target s0=y, s1=s; ours s0=s, s1=y). No effect: register on y or s, splitting n decl/init. 'y -= 16' before plain while: 98.2% (nop lost). Without the pragma the y-16 is copy-propagated into the call (96.9%). Register-only: permuter candidate. */
#include "symbols.h"

extern int FUN_0012a0f8(char *);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

static inline int conv(int c)
{
    if (c == ' ') {
        return -1;
    } else if (c == '?') {
        return 45;
    } else if (c == '!') {
        return 44;
    } else if (c == ',') {
        return 10;
    } else if (c == '.') {
        return 11;
    } else if (c == '+') {
        return 12;
    } else if (c == '-') {
        return 13;
    } else if (c >= 'A' && c < 'O') {
        return c - 49;
    } else if (c >= 'O' && c < '[') {
        return c - 47;
    } else if (c >= '0' && c < ':') {
        c -= 48;
    }
    return c;
}

static inline int drawChar(int x, int y, int c)
{
    if (c != -1) {
        FUN_00302ea0(x, y,-22477, 16, 32, (c % 16) * 16, (c / 16) * 32 + 416, 16, 32, 255, 0, 1);
        return x + 16;
    }
    return x + 16;
}

#pragma push
#pragma opt_propagation off
/* FUN_003394c0 0x3394C0, 560 bytes */
void FUN_003394c0(int x, int y, char *s)
{
    int n;
    int c;

    n = FUN_0012a0f8(s);

    x -= (n / 2) * 16;
    if (n % 2) {
        x -= 8;
    }
    if (*s) {
        y -= 16;
        do {
            c = conv(*s);
            x = drawChar(x, y, c);
            s++;
        } while (*s);
    }
}
#pragma pop
