#include "symbols.h"

extern char s_364290[];
extern char s_3642a0[];
extern char s_3642b0[];
extern int g_9bcee0[4];
extern int g_9bcee4;
extern int g_9bcee8;
extern int g_9bceec;
extern int g_9bcef8;
extern int g_9bcf04;
extern int g_9bcf1c;
extern int g_9bcf10;
extern void director_registerSpriteBank(int, int, char *, char *, char *, int, int);

/* scene_GamePlayLoadPackImages 0x18F790, 240 bytes */
/* desc: Binds entries 1 to 4 of pack 5 and uploads entry 0 as a file during gameplay loading. */
int scene_GamePlayLoadPackImages(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        g_9bcee0[i] = file_getPackEntry(5, i + 1);
    }
    g_9bcef8 = g_9bcee0[0];
    g_9bcf04 = g_9bcee4;
    g_9bcf10 = g_9bcee8;
    g_9bcf1c = g_9bceec;
    gfx_requestTexUploadStub(s_364290);
    file_clearLoadBuffers();
    director_registerSpriteBank(file_getPackEntry(5, 0), 0, s_364290, s_3642a0, s_3642b0, 2, 0);
    file_clearLoadBuffers();
    return 1;
}
