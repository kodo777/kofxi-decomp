/* NON-MATCHING best attempt: best 84.8%: compiler emits the aac (a3) conversion before aa8 (t0) and folds the (float)t0 reconversion (392 vs 404 bytes); tried decl/stmt order of t0/a3, inlining t0 into x (74.6%), y-before-x (72%) */
#include "symbols.h"

void FUN_003411b0(int a, int b, int c, int d);

/* FUN_003414a0 0x3414A0, 416 bytes */
void FUN_003414a0(unsigned int a0, unsigned int a1)
{
    int a2 = (int)(128.0f * g_1ddea94);
    int a3, t0, x, y;
    a3 = (int)(2048.0f - (float)(g_1ddeaac >> 1) * g_1ddea94);
    t0 = (int)(2048.0f - (float)(g_1ddeaa8 >> 1) * g_1ddea94);
    x = (int)((float)t0 + (g_1ddea98 + (float)(a0 * a2)));
    y = (int)((float)a3 + (g_1ddea9c + (float)(a1 * a2)));
    if (x + a2 < 1024) {
        a2 = 0;
    }
    FUN_003411b0(x, y, a2, a3);
}
