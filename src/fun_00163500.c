#include "symbols.h"

extern void actor_initCommonWork();
extern void gfx_initSpriteWork();
extern void *charRes_get();
extern char s_3636e8[];

/* actor_partnerInitWork 0x163500, 240 bytes */
/* desc: Initialises a newly created partner object's position, facing, resources and sprite layers from its parent. */
void actor_partnerInitWork(unsigned char *a0, unsigned char *a1)
{
    unsigned char *s1 = *(unsigned char **)(a1 + 16);
    unsigned char *s0 = *(unsigned char **)(a0 + 16);
    int i;
    actor_initCommonWork(s1[220] | 0x8000, *(unsigned short *)(s0 + 234), s0);
    *(float *)(s0 + 144) = *(float *)(s1 + 144);
    *(float *)(s0 + 148) = *(float *)(s1 + 148);
    *(short *)(s0 + 1516) = 0;
    *(short *)(s0 + 1518) = 0;
    s0[140] = s1[140];
    s0[140] |= 0x3c;
    *(short *)(s0 + 0) = *(short *)(s1 + 0);
    *(short *)(s0 + 2) = *(short *)(s1 + 2);
    *(int *)(s0 + 72) = 0;
    *(int *)(s0 + 76) = 0;
    *(float *)(s0 + 4) = *(float *)(s1 + 4) - 0.001f;
    gfx_initSpriteWork(s0 + 156);
    *(void **)(s0 + 156) = charRes_get(*(unsigned short *)(s0 + 234));
    *(char **)(s0 + 160) = s_3636e8;
    for (i = 0; i < 3; i++) {
        actor_copySpriteLayer(s0 + 668, s1 + 668);
        s1 += 40;
        s0 += 40;
    }
}
