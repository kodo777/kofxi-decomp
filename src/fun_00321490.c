#include "symbols.h"
extern signed char g_9bd9a0;
extern char g_3d0a18[];
extern char g_403ec8[];
extern char g_1dc7010[];
extern char g_1dc0410[];
int file_loadCharResStep(unsigned char a);
extern int file_loadCharResNow(unsigned char);
int scene_GamePlayLoadCommonSpriteStep(int a);

/* scene_GamePlayLoadCommonSpriteStep 0x321490, 320 bytes */
/* desc: Staged loader for the common sprite data and its textures; returns 1 when done. */
int scene_GamePlayLoadCommonSpriteStep(int a)
{
    int st = g_9bd9a0;
    switch (st) {
    case 0:
        if (file_loadCharResStep(a)) {
            file_loadCharResTextures((unsigned char)a, (int *)g_3d0a18, g_1dc7010, g_1dc0410, (char *)0x4000);
            g_9bd9a0++;
        }
        break;
    case 1:
        gfx_requestTexUploadStub(g_3d0a18);
        g_9bd9a0++;
        break;
    case 2:
        if (g_3663c0 == -1) {
            g_9bd9a0 = st + 1;
        }
        break;
    case 3:
        if (gfx_bindCommonPalettes(g_403ec8)) {
            g_9bd9a0++;
        }
        break;
    case 4:
        g_9bd9a0 = 0;
        return 1;
    default:
        g_9bd9a0 = 0;
        break;
    }
    return 0;
}
/* scene_GamePlayLoadCommonSprite 0x3215D0, 704 bytes */
/* desc: Loads the common sprite data and sets up its textures in one call. */
int scene_GamePlayLoadCommonSprite(int a)
{
    file_loadCharResNow(a);
    file_loadCharResTextures((unsigned char)a, (int *)g_3d0a18, g_1dc7010, g_1dc0410, (char *)0x4000);
    gfx_requestTexUploadStub(g_3d0a18);
    gfx_bindCommonPalettes(g_403ec8);
    return 1;
}

typedef struct Slot {
    int pad0, pad1;
    int w8, wC, w10, w14, w18, w1C;
    char b20, b21;
    short pad22;
    int w24, w28, w2C, w30, w34;
} Slot;

int func_00321640(void)
{
    return 0;
}

int func_00321650(void *unused, Slot *s, unsigned char t)
{
    switch (t) {
    case 1:
        s->w8 = 0;
        s->w10 = 0;
        s->w18 = 0;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = 0;
        s->w14 = 0;
        s->w1C = 0;
        s->w34 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 0;
}

int func_003216B0(short *p, Slot *s, unsigned char t)
{
    short v = p[0];
    switch (t) {
    case 1:
        s->w8 = v;
        s->w10 = 0;
        s->w18 = 0;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = v;
        s->w14 = 0;
        s->w1C = 0;
        s->w34 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 2;
}

int func_00321730(short *p, Slot *s, unsigned char t)
{
    int v = p[0];
    switch (t) {
    case 1:
        s->w8 = 0;
        s->w10 = v << 8;
        s->w18 = 0;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = 0;
        s->w14 = v << 8;
        s->w1C = 0;
        s->w34 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 2;
}

int func_003217A0(short *p, Slot *s, unsigned char t)
{
    int v = p[0];
    int w = p[1];
    switch (t) {
    case 1:
        s->w8 = 0;
        s->w10 = v << 8;
        s->w18 = w << 4;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = 0;
        s->w14 = v << 8;
        s->w1C = w << 4;
        s->w34 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 4;
}

int func_00321820(short *p, Slot *s, unsigned char t)
{
    int v = p[0];
    switch (t) {
    case 1:
        s->w8 = 0;
        s->w18 = v << 4;
        s->w30 = 0;
        s->w24 = 0;
        s->b20 = 1;
        break;
    case 2:
        s->wC = 0;
        s->w1C = v << 4;
        s->w30 = 0;
        s->w28 = 0;
        s->b21 = 1;
        break;
    }
    return 2;
}
