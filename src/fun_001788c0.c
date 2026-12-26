#include "symbols.h"

extern void gfx_queueStringQuad(char *p, char *q, float a, int e, float b, int f, float c, int g, int h, float *v, float d, float w);

/* gfx_drawString 0x1788C0, 208 bytes */
/* desc: Builds default draw parameters and draws a string at the given position with the given font. */
void gfx_drawString(char *p, char *q, float a, float b, int e, int f, float c, float d, int g, int h)
{
    float buf[12];
    gfx_initQuadParams(buf);
    gfx_queueStringQuad(p, q, a, e, b, f, c, g, h, buf, d, d);
}
