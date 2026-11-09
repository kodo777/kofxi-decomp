/* NON-MATCHING best attempt: interrupted run, never verified */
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

extern void FUN_0019f350(void *dst, void *src, int a, int w, int h);
extern void FUN_0019f360(void *a, void *b, int c, int d);
void FUN_00177cf0(Hdr *h, int *out);

/* FUN_00177cc0 0x177CC0 */
void FUN_00177cc0(Hdr *h)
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
            FUN_0019f350(p, src, fl, w, hh);
            FUN_0019f360(o, p, base + i, 0x40800000);
            i++;
            src += stride;
            p += 36;
            o += 3;
        } while (i < n);
    }
}
