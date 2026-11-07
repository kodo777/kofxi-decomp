/* NON-MATCHING best attempt: best 95.3%: only register alloc/order differs: target keeps t&0xff in v1 (same reg as lbu) and loads lw a0,0xb0(s3) before andi, then lw a1,0x140(s1); ours uses a2 for t and loads 0x140 into v1. Tried u8 vs int t, hoisting idx, pointer arithmetic src, t=t&0xff */
#include "symbols.h"

extern void sceVu0CopyVector(float *v0, float *v1);

/* FUN_0030b980 0x30B980, 208 bytes */
void FUN_0030b980(void *unused, char *arg)
{
    unsigned char *p = *(unsigned char **)(arg + 0x10);
    unsigned int i;
    int *q;
    if (p[0x12F] != 0) {
        for (i = 0, q = (int *)p; i < 3; i++, q++) {
            unsigned char t = p[0x12C + i];
            if (t != 0) {
                int idx = *(int *)(arg + 0xB0) << 4;
                int u = t & 0xff;
                float *src = (float *)(q[0x140 / 4] + idx);
                if (u == 1) {
                    sceVu0CopyVector((float *)(p + 0xD0), src);
                } else if (u == 2) {
                    sceVu0CopyVector((float *)(p + 0xC0), src);
                } else {
                    sceVu0CopyVector((float *)(p + 0xB0), src);
                }
            }
        }
    }
}
