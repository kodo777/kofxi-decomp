#include "symbols.h"

/* hud_drawStartPrompt 0x174CF0, 592 bytes */
/* desc: Draws one of two prompt strings at fixed or per-side positions according to the entry flags and the counts in the input
 * buffers. */
void hud_drawStartPrompt(int a0, int b0, int c)
{
    unsigned char *a = (unsigned char *)a0;
    unsigned char *b = (unsigned char *)b0;
    int i, j, n;

    if (g_9bdad8 & 3) {
        if (a[0] == 0) {
            if (a[1] != 0) {
                for (i = 0; i < g_9bdaa0; i++) {
                    float x = g_3636f0[i * 2 + 4];
                    float y = g_3636f0[i * 2 + 5];
                    n = 0;
                    for (j = 0; j < g_9bdaa0; j++) {
                        if (b[j * 8 + 22] != 1 && *(unsigned short *)(b + j * 8 + 20) <= 0)
                            n++;
                    }
                    if (n >= 2)
                        gfx_drawString(272.0f, 328.0f, 17.0f, 512.0f, s_366150, g_9bd538, 0, 1, -1, 0);
                    else
                        gfx_drawString(x, y, 17.0f, 512.0f, s_366150, g_9bd538, 0, 1, -1, 0);
                }
            } else {
                gfx_drawString(278.0f, 328.0f, 17.0f, 512.0f, s_366150, g_9bd538, 0, 1, -1, 0);
            }
        } else {
            gfx_drawString(278.0f, 328.0f, 17.0f, 512.0f, s_366150, g_9bd538, 0, 1, -1, 0);
        }
    } else {
        gfx_drawString(250.0f, 328.0f, 17.0f, 512.0f, s_366148, g_9bd538, 0, 1, -1, 0);
    }
}
