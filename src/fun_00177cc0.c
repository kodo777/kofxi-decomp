#include "symbols.h"

typedef struct {
    int *out;
    int base;
    unsigned int flags;
    int off;
    short w;
    short h;
    unsigned char cols;
    unsigned char rows;
    unsigned char pad[2];
    unsigned char kind;
} Hdr;

extern void gfx_setTextureInfoStub(void *dst, void *src, int a, int w, int h);
extern void gfx_loadTextureStub(void *a, void *b, int c, int d);
void FUN_00177cf0(Hdr *h, int *out);

/* result_loadVtransTexture 0x177CC0 */
/* desc: Loads a texture for an entry from the data of the resource its flags link to. */
void result_loadVtransTexture(Hdr *h)
{
    int idx = (h->flags >> 12) - 1;
    Hdr *t = (Hdr *)*(int *)((char *)g_9ba580 + idx * 4);
    FUN_00177cf0(t, h->out);
}

/* FUN_00177cf0 0x177CF0 */
void FUN_00177cf0(Hdr *h, int *out)
{
    char buf[9216];
    int i;
    int n = h->cols * h->rows;
    int w = h->w;
    int hh = h->h;
    int stride = w * hh * 2;
    int base = h->base;
    int fl = h->kind | 0x100;
    char *src = (char *)h + h->off;
    char *p;
    int *o;
    i = 0;
    if (i < n) {
        o = out;
        p = buf;
        do {
            gfx_setTextureInfoStub(p, src, fl, w, hh);
            gfx_loadTextureStub(o, p, base + i, 0x40800000);
            i++;
            src += stride;
            p += 36;
            o += 3;
        } while (i < n);
    }
}
