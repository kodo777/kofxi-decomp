/* NON-MATCHING best attempt: best 97.3%: only register allocation differs (loop-3 pointers/counter a4-a6 vs target a3,t0-t2; loop2 pointers swapped). Tried do-while (avoids x-unroll), decl order of ptrs, separate counters per loop, int n. */
#include "symbols.h"

extern unsigned char g_415508;
extern unsigned char g_415510[];
extern unsigned char g_4155a0[];
extern unsigned char g_4155b0[];

/* FUN_0012f7f0 0x12F7F0, 368 bytes */
void FUN_0012f7f0(void)
{
    int i, j;
    unsigned char *row, *p, *b, *a, *s;
    int n;

    i = 0;
    row = g_415510;
    do {
        j = 0;
        p = row;
        do {
            p[0] = 0;
            j++;
            p[1] = 0;
            p += 2;
        } while (j < 11);
        i++;
        row += 22;
    } while (i < 6);
    i = 0;
    b = g_4155b0;
    a = g_4155a0;
    do {
        b[0] = 0x80;
        i++;
        a[0] = 0x80;
        b[1] = 0x80;
        a[1] = 0x80;
        b[2] = 0x80;
        a[2] = 0x80;
        b += 3;
        a += 3;
    } while (i < 4);
    j = 0;
    s = (unsigned char *)g_sides;
    b = g_4155b0;
    a = g_4155a0;
    do {
        int x = j + s[0x15c] * 2;
        int y = j + s[0x17c] * 2;
        int z = j + s[0x19c] * 2;
        b[0] = x;
        a[0] = x;
        j++;
        b[1] = y;
        a[1] = y;
        s += 0x248;
        b[2] = z;
        a[2] = z;
        b += 3;
        a += 3;
    } while (j < 2);
    n = 6;
    i = 0;
    b = g_4155b0;
    a = g_4155a0;
    do {
        j = 0;
        do {
            if (b[j] == 0x80) {
                b[j] = n;
                a[j] = n;
                n++;
            }
            j++;
        } while (j < 3);
        i++;
        b += 3;
        a += 3;
    } while (i < 4);
    g_415598 = 0;
    g_415508 = 0;
}
