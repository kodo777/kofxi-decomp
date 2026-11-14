/* NON-MATCHING best attempt: best 79.5%: register allocation shifted (target r=t6,b=t5,c4=t4; ours r=t5,b=t4,c4=v1), early-exit r<64 branch shape differs (target plain bnez to epilogue with c2=0 in slot, a2=u*8 hoisted). Callee takes 12 args (a0..t3 + 4 stack: 128,128,128,(s+1)>>1); tried return/goto/decl order */
#include "symbols.h"

extern void FUN_0032e0f0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_0032e360(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_0032e5e0(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_0032ea10(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_0032ee30(int, int, int, int, int, int, int, int, int, int, int, int);
extern void FUN_0032f250(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00206b30 0x206B30, 704 bytes */
void FUN_00206b30(int x, int y, int u, int v, int s, unsigned char fl)
{
    int r = x + u * 16;
    int b = y + v * 16;
    int c2, c4, c3, c1, k;

    if (fl & 2) {
        k = u * 8;
        if (r < 64) goto done;
        c2 = 0;
        if (r > 304) {
            c2 = (r - 304) / 2;
            r = 304;
        }
        if (x < 64) {
            k -= (64 - x) / 2;
            x = 64;
        }
        c2 <<= 4;
        c4 = k * 16 - 8;
    } else {
        c4 = 0;
        c2 = u * 128 + 8;
        c4 <<= 4;
    }
    if (fl & 1) {
        c3 = 0;
        k = v * 8 - 8;
        if (y < 80) {
            k -= (80 - y) / 2;
            y = 80;
        }
        if (b > 400) {
            c3 = (b - 400) / 2;
            b = 400;
        }
        c3 <<= 4;
        c1 = k * 16 - 8;
    } else {
        k = 0;
        if (y < 80) {
            k = (80 - y) / 2;
            y = 80;
        }
        c3 = v * 8;
        if (b > 416) {
            c3 = c3 - (b - 416) / 2;
            b = 416;
        }
        c3 <<= 4;
        c1 = k * 16 + 8;
    }
    switch (g_9cb281) {
    case 0: FUN_0032e0f0(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, (s + 1) >> 1); break;
    case 1: FUN_0032e360(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, (s + 1) >> 1); break;
    case 2: FUN_0032e5e0(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, (s + 1) >> 1); break;
    case 3: FUN_0032ea10(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, (s + 1) >> 1); break;
    case 4: FUN_0032ee30(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, (s + 1) >> 1); break;
    case 5: FUN_0032f250(x, y, r, b, c4, c1, c2, c3, 128, 128, 128, (s + 1) >> 1); break;
    }
done:
    return;
}
