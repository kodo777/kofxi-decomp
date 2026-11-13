/* NON-MATCHING best attempt: best 92.1%: y-16 not hoisted before loop (target addiu s0,s0,-16 in place, s0=y/s1=str; ours s1=y/s0=str), 24 bytes shorter (target has nop padding after branches). Tried y-=16 at several positions, y-16 in call, char ch local, copy of string ptr */
#include "symbols.h"

extern int FUN_0012a0f8(char *);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_003394c0 0x3394C0, 560 bytes */
void FUN_003394c0(int x, int y, char *s)
{
    int c;
    int n = FUN_0012a0f8(s);

    x -= (n / 2) * 16;
    if (n % 2) {
        x -= 8;
    }
    y -= 16;
    while (*s) {
        char ch = *s;
        c = ch;
        if (c == ' ') {
            c = -1;
        } else if (c == '?') {
            c = 45;
        } else if (c == '!') {
            c = 44;
        } else if (c == ',') {
            c = 10;
        } else if (c == '.') {
            c = 11;
        } else if (c == '+') {
            c = 12;
        } else if (c == '-') {
            c = 13;
        } else if (c >= 'A' && c < 'O') {
            c -= 49;
        } else if (c >= 'O' && c < '[') {
            c -= 47;
        } else if (c >= '0' && c < ':') {
            c -= 48;
        }
        if (c != -1) {
            FUN_00302ea0(x, y, -22477, 16, 32, (c % 16) * 16, (c / 16) * 32 + 416, 16, 32, 255, 0, 1);
        }
        x += 16;
        s++;
    }
}
