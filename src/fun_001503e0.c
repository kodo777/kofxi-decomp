#include "symbols.h"

extern float g_35e4c0[];

#define C(k) { float v = s[k]; a[k] = v; b[k] = v; c[k] = v; }

/* result_initScoreRankings 0x1503E0, 400 bytes */
/* desc: Fills the three score ranking tables from the default data. */
void result_initScoreRankings(void)
{
    int i = 0;
    float *s = g_35e4c0;
    float *a = (float *)g_92ee90;
    float *b = (float *)g_92edf0;
    float *c = (float *)g_92ed50;
    for (; i < 10; i += 5) {
        C(0) C(1) C(2) C(3) C(4) C(5) C(6) C(7) C(8) C(9)
        C(10) C(11) C(12) C(13) C(14) C(15) C(16) C(17) C(18) C(19)
        s += 20;
        a += 20;
        b += 20;
        c += 20;
    }
}
