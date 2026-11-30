#include "symbols.h"
void FUN_00102ab0(int a, int b, int c);

extern int g_1d11db8;
extern char g_9be690[];
extern char s_4035c8[];
extern void pool_freeBlockCoalesce(int p);
void FUN_001010b8(int a);
int FUN_00101058(char *p, int a);
int FUN_00101150(int a, int b);
void FUN_001284a8(char *, ...);

/* gfx_playLogoSequence 0x307870, 320 bytes */
/* desc: Shows the five logo images in turn, each with a fade in and out. */
void gfx_playLogoSequence(void)
{
    int i, j;

    g_1d11d48 = 0x80;
    g_1d11db8 = heap_allocFirstFit64(0x140000);
    for (i = 0; i < 5; i++) {
        gfx_loadLogoImage(i);
        for (j = 0; j < 194; j++) {
            FUN_001010b8(0);
            gfx_updateScreenOffset();
            FUN_0010cee0(0);
            FUN_0010cee0(0);
            FUN_00101150(0, 0);
            if (FUN_00101058(g_9be690, j) != 0) {
                FUN_001284a8(s_4035c8);
            }
            FUN_00101150(0, 0);
            gfx_setStillFadeByFrame(j);
            gfx_drawStillImageTiles();
            FUN_00102ab0(g_9be688, 0, 0);
            if (FUN_00101150(0, 0) != 0) {
                for (;;) {
                }
            }
        }
    }
    pool_freeBlockCoalesce(g_1d11db8);
}
