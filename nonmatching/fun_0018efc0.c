/* NON-MATCHING best attempt: best 23.1%: target spills many field-address temps to stack (frame 0x110, separate lui/addiu per field global ((char *)&g_charRes[0].f6c)/be/c0/c2/9bbd60 + lq/sq-spilled base pointers); tried CharRes member access (19.7%), u16 field pointers, char-offset arithmetic, separate extern char globals + off; none reproduce the spill pattern */
#include "symbols.h"

void FUN_0019f350(char *a, char *b, int c, int d, int e);
void FUN_0019f360(char *a, char *b, char *c, float d);

/* FUN_0018efc0 0x18EFC0, 560 bytes */
void FUN_0018efc0(unsigned short id, int *out, char *p5, char *p4, char *p7)
{
    int off = g_charSlot[id] * 0x98;
    unsigned short *c70 = (unsigned short *)(((char *)&g_charRes[0].f70) + off);
    unsigned short *c6e = (unsigned short *)(((char *)&g_charRes[0].f6e) + off);
    unsigned short *c72 = (unsigned short *)(((char *)&g_charRes[0].f72) + off);
    int *c10 = (int *)(((char *)&g_charRes[0].f10) + off);
    int i, j, k = 0;
    char *src;
    *c6e >>= 4;
    *c70 >>= 4;
    *c72 <<= 4;
    *c10 <<= 4;
    for (i = 0; i < *(unsigned short *)(((char *)&g_charRes[0].f6c) + off); i++) {
        CharRes *r = (CharRes *)((char *)g_charRes + off);
        unsigned short *n = (unsigned short *)&r->f6e;
        src = (char *)r->f00 + ((i * (*n * 16)) << 5);
        for (j = 0; j < *n && j + i * *n < *(unsigned short *)&r->f70; j++) {
            FUN_0019f350(p4, src, 0x500, r->f0c, r->f10);
            FUN_0019f360(p5, p4, p7 + k, 4.0f);
            p4 += 36;
            p5 += 12;
            src += *(unsigned short *)&r->f72;
            k++;
        }
    }
    out[1] = *c70;
}
