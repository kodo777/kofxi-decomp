/* NON-MATCHING best attempt: best 87.9%: target doesn't keep y in an s-reg (s0=a1-16 recomputed inside loop, a1 not preserved across call), base in s1/str s2/x s3, extra dsll32/dsra32 of char c; tried char cast of kind, char ch local, do-while, y-=16 (wrong semantics) */
#include "symbols.h"

extern void FUN_00302ea0(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, int s1, int s2, int s3);

/* FUN_003396f0 0x3396F0, 256 bytes */
void FUN_003396f0(int x, int y, char *str, int kind)
{
    int base;

    if ((char)kind == 0) {
        base = 320;
    } else if ((char)kind == 2) {
        base = 448;
    } else {
        base = 384;
    }
    if (*str != 0) {
        do {
            char ch = *str;
            FUN_00302ea0(x, y - 16, -22477, 16, 16, ((ch - 32) % 16) * 16, base + ((ch - 32) / 16) * 16, 16, 16, 255, 0, 1);
            str++;
            x += 16;
        } while (*str != 0);
    }
}
