#include "symbols.h"

extern unsigned char g_9bced0;
extern int g_9bcee0[4];
extern int g_9bcee4;
extern int g_9bcee8;
extern int g_9bceec;
extern int g_9bcef8;
extern int g_9bcf04;
extern int g_9bcf10;
extern int g_9bcf1c;
extern char s_364290[];
extern char s_3642a0[];
extern char s_3642b0[];
extern int gfx_isTexUploadDone(void);
extern void file_resetLoadStatus(void);
extern void director_registerSpriteBank(int a, int b, char *c, char *d, char *e, int f, int g);

/* scene_GamePlayLoadPackImagesStep 0x18F5F0, 416 bytes */
/* desc: Non-blocking multi-frame version of the pack image load, returning 1 when done. */
int scene_GamePlayLoadPackImagesStep(void)
{
    int i;

    switch (g_9bced0) {
    case 0:
        for (i = 0; i < 4; i++) {
            g_9bcee0[i] = file_getPackEntry(5, i + 1);
        }
        g_9bced0 = 0x20;
        break;
    case 0x20:
        g_9bcef8 = g_9bcee0[0];
        g_9bcf04 = g_9bcee4;
        g_9bcf10 = g_9bcee8;
        g_9bcf1c = g_9bceec;
        g_9bced0 = 0x21;
    case 0x21:
        gfx_requestTexUploadStub(s_364290);
        g_9bced0 = 0x22;
        break;
    case 0x22:
        if (gfx_isTexUploadDone()) {
            file_clearLoadBuffers();
            file_resetLoadStatus();
            g_9bced0 = 0x30;
        }
        break;
    case 0x30:
        director_registerSpriteBank(file_getPackEntry(5, 0), 0, s_364290, s_3642a0, s_3642b0, 2, 0);
        file_clearLoadBuffers();
        g_9bced0 = 0x40;
        break;
    case 0x40:
        return 1;
    }
    return 0;
}
