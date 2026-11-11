/* NON-MATCHING best attempt: best 74.2%: CW folds k=0 index and the null check on &flags; target keeps 'sll a1,2/addu sp' index and a0!=NULL check around zero-loop (inlined helper?), reg alloc for pointers differs. Tried {0} init, explicit z-loop, k index */
#include "symbols.h"

/* FUN_0015cde0 0x15CDE0, 400 bytes */
void FUN_0015cde0(float *dst, float *src, unsigned char type)
{
    unsigned char flags[4] = {0, 0, 0, 0};
    int k = 0;
    float a[2];
    float b[2];
    int i;
    int j;
    float *pa;
    float *pb;
    float *pc;
    float *pd;
    unsigned char *pf;

    switch (type) {
    case 0:
        break;
    case 1:
        FUN_0015ca80(1, flags, src);
        pa = a;
        pb = b;
        pf = flags;
        for (i = 0; i < 4; i++) {
            if (*pf) {
                *pa++ = src[i * 4 + 1];
            } else {
                *pb++ = src[i * 4 + 1];
            }
            pf++;
        }
        break;
    }
    pa = &a[k];
    pb = &b[k];
    pf = flags;
    for (j = 0; j < 4; j++) {
        switch (*pf) {
        case 1: {
            float x = *pb++;
            float y = *pa++;
            dst[0] = src[0];
            dst[1] = x + (x - y);
            dst[2] = src[2];
            break;
        }
        default:
            dst[0] = src[0];
            dst[1] = src[1];
            dst[2] = src[2];
            break;
        }
        ((int *)dst)[3] = ((int *)src)[3];
        pf++;
        src += 4;
        dst += 4;
    }
}
