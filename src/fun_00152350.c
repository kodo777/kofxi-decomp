#include "symbols.h"
extern void gfx_drawWorldVerts2d(int color, int c, float *pts, int n, float a, float b);

extern void stage_getPartRecord(void *out, unsigned short a);
extern void stage_getTextureSize(void *out, short a);
extern void stage_setQuadUvs(void *p, float a, float b, float c, float d, float e, float f);
extern void stage_setQuadColors(void *p, int a, int b, int c, int d, unsigned int e);
extern void gfx_stepAlphaRamp(void *p);

/* stage_drawObjectParts 0x152350, 1088 bytes */
/* desc: Builds and draws the quads for each of an object's six sprite parts. */
void stage_drawObjectParts(int arg)
{
    char *obj = (char *)arg;
    float quad[12];
    struct { short a0; unsigned short v[4]; } a;
    unsigned short b[2];
    int i;
    char *s2;
    char *s0;
    char *s1 = obj + 0x8c;

    if (g_9ba208 & 0x400) {
        short x = *(short *)obj;
        short y = *(short *)(obj + 2);
        quad[0] = x - 8;
        quad[1] = y;
        quad[2] = x + 8;
        quad[3] = y;
        quad[4] = x;
        quad[5] = y - 8;
        quad[6] = x;
        quad[7] = y + 8;
        gfx_drawWorldVerts2d(0xff00ff, 0, quad, 4, 1.0f, 0.001f + *(float *)(obj + 4));
    }
    for (i = 0, s2 = obj; i < 6; i++, s2 += 0x28) {
        *(char **)(s1 + 4) = s_35e7b8;
        *(int *)(s1 + 0x7c) = 1;
        s0 = s2 + 0x13c;
        if (*(unsigned char *)s0 == 0)
            continue;
        *(unsigned char *)(s1 + 0x8a) = *(unsigned char *)(s0 + 0x14) ^ *(unsigned char *)(obj + 0x78);
        if (*(unsigned char *)(s1 + 0x8a) & 2)
            *(short *)(s1 + 0x86) = -(short)math_truncFloat(*(short *)(s0 + 0xe) * *(float *)(obj + 0x7c));
        else
            *(short *)(s1 + 0x86) = math_truncFloat(*(short *)(s0 + 0xe) * *(float *)(obj + 0x7c));
        if (*(unsigned char *)(s1 + 0x8a) & 1)
            *(short *)(s1 + 0x88) = -(short)math_truncFloat(*(short *)(s0 + 0x10) * *(float *)(obj + 0x80));
        else
            *(short *)(s1 + 0x88) = math_truncFloat(*(short *)(s0 + 0x10) * *(float *)(obj + 0x80));
        stage_getPartRecord(&a, *(unsigned short *)(s0 + 8));
        stage_getTextureSize(b, a.a0);
        *(int *)(s1 + 0x78) = 0;
        switch (*(unsigned char *)(s0 + 0x15)) {
        case 0:
            *(int *)(s1 + 0x78) = 0;
            break;
        case 1:
            *(int *)(s1 + 0x78) = 0;
            break;
        case 2:
            *(int *)(s1 + 0x78) = 0x2000;
            break;
        case 3:
            *(int *)(s1 + 0x78) = 0;
            break;
        }
        *(unsigned short *)(s1 + 0x82) = a.v[2];
        *(unsigned short *)(s1 + 0x84) = a.v[3];
        *(unsigned char *)(s1 + 0x8b) = 0;
        *(short *)(s1 + 0x80) = a.a0;
        stage_setQuadUvs(s1 + 8, (float)(unsigned int)a.v[0], (float)(unsigned int)a.v[1], (float)(unsigned int)a.v[2],
                     (float)(unsigned int)a.v[3], (float)(unsigned int)b[0], (float)(unsigned int)b[1]);
        gfx_stepAlphaRamp(s0 + 0x16);
        stage_setQuadColors(s1 + 8, 0xffffff, 0xffffff, 0xffffff, 0xffffff, *(unsigned char *)(s0 + 0x1a));
        stage_drawObjectPartQuad(obj);
    }
}
