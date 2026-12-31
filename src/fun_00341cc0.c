#include "symbols.h"
extern void menu_backgroundTask(void);
#include "divcheck.h"

extern void FUN_0014e3f0(int, int);
extern void scene_GalleryReturnFromDemo(void);
extern char s_404f08[];
extern unsigned g_3d3ee8[];
extern unsigned g_3d3ef8[];
extern int g_1ddea70;
#define g_1ddea94 (*(volatile float *)&g_1ddea94)
#define g_1ddeaa8 (*(volatile unsigned int *)&g_1ddeaa8)
#define g_1ddeaac (*(volatile unsigned int *)&g_1ddeaac)
#define g_1ddea78 (*(volatile int *)&g_1ddea78)

/* scene_GalleryViewerUpdate 0x341CC0, 2048 bytes */
/* desc: Handles panning, zooming, switching to adjacent unlocked pictures and exiting in the gallery viewer. */
void scene_GalleryViewerUpdate(void)
{
    int pad = (short)(*(short *)&g_9bea20 | *(short *)&g_9bea2c);
    int pad2 = (short)(*(short *)&g_9bea22 | *(short *)&g_9bea2e);
    short s2;
    int s3, s1;

    if (pad & 0x80) {
        g_1ddea98 += 2.0f;
        if (pad & 0x800) g_1ddea98 += 4.0f;
    }
    if (pad & 0x20) {
        g_1ddea98 -= 2.0f;
        if (pad & 0x800) g_1ddea98 -= 4.0f;
    }
    if (pad & 0x40) {
        g_1ddea9c -= 2.0f;
        if (pad & 0x800) g_1ddea9c -= 4.0f;
    }
    if (pad & 0x10) {
        g_1ddea9c += 2.0f;
        if (pad & 0x800) g_1ddea9c += 4.0f;
    }
    if (pad & 0x8000) {
        g_1ddea94 -= 0.05f;
        if (g_1ddea94 < 0.25f) g_1ddea94 = 0.25f;
    }
    if (g_1dde818 <= 2) return;
    {
        if (pad & 0x1000) {
            g_1ddea94 += 0.05f;
            if (!(g_1ddea94 <= 2.0f)) g_1ddea94 = 2.0f;
        }
        {
            float v = 320.0f + (float)g_1ddeaa8 / 2.0f * g_1ddea94;
            if (!(g_1ddea98 < v)) g_1ddea98 = v;
        }
        {
            float v = -(320.0f + (float)g_1ddeaa8 / 2.0f * g_1ddea94);
            if (g_1ddea98 < v) g_1ddea98 = v;
        }
        {
            float v = -(224.0f + (float)g_1ddeaac / 2.0f * g_1ddea94);
            if (g_1ddea9c < v) g_1ddea9c = v;
        }
        {
            float v = 224.0f + (float)g_1ddeaac / 2.0f * g_1ddea94;
            if (!(g_1ddea9c <= v)) g_1ddea9c = v;
        }
        s2 = pad2;
        if (s2 & 0x2000) {
            FUN_0014e3f0(0x126, 0);
            scene_GalleryViewerFitPicture();
        }
        if (s2 & 0x4000) {
            FUN_0014e3f0(0x13e, 0);
            g_1ddea70 = 3;
            g_9bea22 = 0;
            g_9bea2e = 0;
            if (g_1ddea78 == 2) {
                scene_GalleryReturnFromDemo();
                return;
            }
            scene_setCurrent((int)scene_GallerySelect);
            g_1dde818 = 0;
            g_1dde7e8 = 0xFF;
            g_1ddea60 = 1;
            g_1dde820 = g_1ddea78 + 15;
            {
                int *t = task_create(menu_backgroundTask, s_404f08, 0, 0x34, 0)->work;
                t[2] = g_1ddea78;
                t[4] = 0x5A;
                t[3] = 1;
                t[4] = 0;
                t[5] = 0;
            }
        } else if (s2 & 0x300) {
            int m = g_1ddea78;
            if (m == 2) {
                int s0 = g_1ddea68 + g_1ddea64 * g_3d3ee8[m];
                s3 = s0;
                if (s2 & 0x200) s1 = 1;
                else if (s2 & 0x100) s1 = -1;
                do {
                    s3 += s1;
                    if (s3 < 16) s3 = g_3d3ef8[g_1ddea78] - 1;
                    else if ((unsigned)s3 >= g_3d3ef8[g_1ddea78]) s3 = 16;
                } while (!scene_GalleryIsEntryUnlocked(s3));
                if (s0 != s3) {
                    g_1ddea64 = (unsigned)s3 / g_3d3ee8[g_1ddea78];
                    g_1ddea68 = (unsigned)s3 % g_3d3ee8[g_1ddea78];
                    g_1dde818 = 0;
                }
            } else {
                int s0 = g_1ddea68 + g_1ddea64 * g_3d3ee8[m];
                s3 = s0;
                do {
                    if (s2 & 0x200) s3++;
                    else if (s2 & 0x100) s3--;
                    if (s3 < 0) s3 = g_3d3ef8[g_1ddea78] - 1;
                    else if ((unsigned)s3 >= g_3d3ef8[g_1ddea78]) s3 = 0;
                } while (!scene_GalleryIsEntryUnlocked(s3));
                if (s0 != s3) {
                    g_1ddea64 = (unsigned)s3 / g_3d3ee8[g_1ddea78];
                    g_1ddea68 = (unsigned)s3 % g_3d3ee8[g_1ddea78];
                    g_1dde818 = 0;
                }
            }
        } else if (s2 & 8) {
            g_1ddea74 = !g_1ddea74;
        }
    }
}
