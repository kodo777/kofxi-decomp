#include "symbols.h"

extern void FUN_00153150(void *out, unsigned short a);
extern void FUN_001531f0(void *out, short a);
extern void FUN_00304290(float a, float b, int color, int c, float *pts, int n);
extern void FUN_00150e70(void *p, float a, float b, float c, float d, float e, float f);
extern void FUN_00150ee0(void *p, int a, int b, int c, int d, unsigned int e);
extern void FUN_00160790(void *p);
extern float FUN_0019f4d0(float x);
extern void FUN_00152790(char *obj);

/* FUN_00152350 0x152350, 1088 bytes */
void FUN_00152350(int arg)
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
        FUN_00304290(1.0f, 0.001f + *(float *)(obj + 4), 0xff00ff, 0, quad, 4);
    }
    for (i = 0, s2 = obj; i < 6; i++, s2 += 0x28) {
        *(char **)(s1 + 4) = s_35e7b8;
        *(int *)(s1 + 0x7c) = 1;
        s0 = s2 + 0x13c;
        if (*(unsigned char *)s0 == 0)
            continue;
        *(unsigned char *)(s1 + 0x8a) = *(unsigned char *)(s0 + 0x14) ^ *(unsigned char *)(obj + 0x78);
        if (*(unsigned char *)(s1 + 0x8a) & 2)
            *(short *)(s1 + 0x86) = -(short)FUN_0019f4d0(*(short *)(s0 + 0xe) * *(float *)(obj + 0x7c));
        else
            *(short *)(s1 + 0x86) = FUN_0019f4d0(*(short *)(s0 + 0xe) * *(float *)(obj + 0x7c));
        if (*(unsigned char *)(s1 + 0x8a) & 1)
            *(short *)(s1 + 0x88) = -(short)FUN_0019f4d0(*(short *)(s0 + 0x10) * *(float *)(obj + 0x80));
        else
            *(short *)(s1 + 0x88) = FUN_0019f4d0(*(short *)(s0 + 0x10) * *(float *)(obj + 0x80));
        FUN_00153150(&a, *(unsigned short *)(s0 + 8));
        FUN_001531f0(b, a.a0);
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
        FUN_00150e70(s1 + 8, (float)(unsigned int)a.v[0], (float)(unsigned int)a.v[1], (float)(unsigned int)a.v[2],
                     (float)(unsigned int)a.v[3], (float)(unsigned int)b[0], (float)(unsigned int)b[1]);
        FUN_00160790(s0 + 0x16);
        FUN_00150ee0(s1 + 8, 0xffffff, 0xffffff, 0xffffff, 0xffffff, *(unsigned char *)(s0 + 0x1a));
        FUN_00152790(obj);
    }
}
