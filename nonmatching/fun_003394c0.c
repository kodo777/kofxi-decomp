/* NON-MATCHING best attempt: best 96.9% (was 92.1%): two static inline helpers fixed the nop padding: conv(c) with return per else-if arm (last arm 'c -= 48;' falling to 'return c;') and drawChar(x,y,c) 'if (c != -1) { call; return x+16; } return x+16;' (duplicated addiu s2,16 + nops). Left: y-16 still not hoisted as addiu s0,s0,-16 before loop (s0/s1 swapped: target s0=y,s1=str), and one missing nop after the first 'b; li a0,-1' block. y-16 in helper call vs passed from caller: same 96.9%. */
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

/* FUN_003394c0 0x3394C0, 560 bytes */
void FUN_003394c0(int x, int y, char *s)
{
    int c;
    int n = FUN_0012a0f8(s);

    x -= (n / 2) * 16;
    if (n % 2) {
        x -= 8;
    }
    while (*s) {
        c = conv(*s);
        x = drawChar(x, y - 16, c);
        s++;
    }
}
