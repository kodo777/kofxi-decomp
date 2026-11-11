#include "symbols.h"

extern char g_1c0a3f0[];
extern void FUN_00101150(int, int);
extern void FUN_001017f0();
extern void FUN_0020d320(int, int, int);
extern void FUN_0020d380(void);

/* FUN_0020d430 0x20D430, 400 bytes */
void FUN_0020d430(void)
{
    int i;
    char *q;
    int v;
    int x;
    char *p;
    char c;

    q = g_9eb7d8 + 0x46400;
    v = 0x3480;
    for (i = 0; i < 4; i++) {
        FUN_00101150(0, 0);
        FUN_001014c8(g_1c0a3f0, v, 4, 0x13, 0, 0, 0x20, 0x20);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a3f0, q);
        q += 0x400;
        v += 8;
    }
    x = 0xd0;
    p = g_1c0a4c0;
    c = *p;
    if (c != 0) {
        do {
            if (c >= 0x30 && c < 0x3a) {
                FUN_0020d320(x, 0xb0, c - 0x30);
            } else if (c == 0x2d) {
                FUN_0020d320(x, 0xb0, 12);
            } else if (c == 0x28) {
                FUN_0020d320(x, 0xb0, 11);
            } else if (c == 0x29) {
                FUN_0020d320(x, 0xb0, 13);
            }
            p++;
            c = *p;
            x += 16;
        } while (c != 0);
    }
    FUN_0020d380();
    g_1c0a080 = 0;
}
