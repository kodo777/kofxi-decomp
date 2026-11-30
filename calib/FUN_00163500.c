/* copy a block of fields between two objects reached via +0x10, then a 3-iteration sub-copy loop */
extern void actor_initCommonWork(unsigned, unsigned, void *);
extern void gfx_initSpriteWork(void *);
extern int  charRes_get(unsigned short);
extern void actor_copySpriteLayer(void *, void *);
extern char DAT_003636e8[];

void actor_partnerInitWork(int a, int b)
{
    unsigned short *s, *d;
    int i;
    s = *(unsigned short **)(b + 0x10);
    d = *(unsigned short **)(a + 0x10);
    actor_initCommonWork(*(unsigned char *)(s + 0x6E) | 0x8000, d[0x75], d);
    *(float *)(d + 0x48) = *(float *)(s + 0x48);
    *(float *)(d + 0x4A) = *(float *)(s + 0x4A);
    d[0x2F6] = 0;
    d[0x2F7] = 0;
    *(unsigned char *)(d + 0x46) = *(unsigned char *)(s + 0x46);
    *(unsigned char *)(d + 0x46) = *(unsigned char *)(d + 0x46) | 0x3C;
    *(short *)d = *(short *)s;
    *((short *)d + 1) = *((short *)s + 1);
    *(int *)(d + 0x24) = 0;
    *(int *)(d + 0x26) = 0;
    *(float *)(d + 2) = *(float *)(s + 2) - 0.001f;
    gfx_initSpriteWork(d + 0x4E);
    *(int *)(d + 0x4E) = charRes_get(d[0x75]);
    *(char **)(d + 0x50) = DAT_003636e8;
    for (i = 0; i < 3; i++) {
        actor_copySpriteLayer(d + 0x14E, s + 0x14E);
        s += 0x14;
        d += 0x14;
    }
}
