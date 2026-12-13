#include "symbols.h"

extern void actor_initCommonWork();
extern int actor_initColorEffectState();
extern void actor_initSpriteLayer();
extern void actor_runVectorOp();
extern unsigned char *side_getMemberActor(int a);
extern char g_3d0a18[];

/* bullet_initWork 0x1641B0, 784 bytes */
/* desc: fills a BULLET/EFFECT work from the owner's position, ids and fields, or from defaults */
void bullet_initWork(unsigned char *a0, unsigned char *s2, int a2)
{
    unsigned char *s0 = *(unsigned char **)(a0 + 16);
    int i;
    unsigned char *s3;
    unsigned char *s1;
    int a;
    int t;
    unsigned short h;
    if (s2) {
        actor_initCommonWork((*(int *)(s2 + 220) & 0x3f) | a2, *(unsigned short *)(s2 + 234), s0);
        t = *(int *)(s2 + 228) & 0x3f;
        *(int *)(s0 + 228) = t;
        *(int *)(s0 + 228) = t | a2;
        s0[1521] = s2[1521];
        *(float *)(s0 + 144) = *(float *)(s2 + 144);
        *(float *)(s0 + 148) = *(float *)(s2 + 148);
        s0[140] = s2[140];
        s0[140] |= 0x3c;
        *(short *)(s0 + 0) = *(short *)(s2 + 0);
        *(short *)(s0 + 2) = *(short *)(s2 + 2);
        *(int *)(s0 + 72) = 0;
        *(int *)(s0 + 76) = 0;
        *(float *)(s0 + 4) = 0.001f + *(float *)(s2 + 4);
        s0[8] = 1;
        *(float *)(s0 + 4) = gfx_nextObjDepth(*(int *)(s0 + 220), s0[8]);
        *(unsigned short *)(s0 + 1506) = *(unsigned short *)(s2 + 1506);
        *(int *)(s0 + 156) = *(int *)(s2 + 156);
        *(int *)(s0 + 160) = *(int *)(s2 + 160);
        *(int *)(s0 + 164) = 0;
        *(int *)(s0 + 168) = *(int *)(s2 + 168);
        *(int *)(s0 + 180) = *(int *)(s2 + 180);
        *(int *)(s0 + 196) = *(int *)(s2 + 196);
        *(int *)(s0 + 184) = *(int *)(s2 + 184);
        *(int *)(s0 + 200) = *(int *)(s2 + 200);
        *(int *)(s0 + 188) = *(int *)(s2 + 188);
        *(int *)(s0 + 204) = *(int *)(s2 + 204);
        *(int *)(s0 + 192) = *(int *)(s2 + 192);
        *(int *)(s0 + 208) = *(int *)(s2 + 208);
        *(int *)(s0 + 172) = *(int *)(s2 + 172);
        *(short *)(s0 + 212) = *(short *)(s2 + 212);
        *(short *)(s0 + 214) = *(short *)(s2 + 214);
        s0[216] = s2[216];
        s0[217] = s2[217];
        actor_initColorEffectState(s0 + 652, actor_getColorSlotBase(*(int *)(s2 + 220)));
        for (i = 0, s3 = s2, s1 = s0; i < 3; i++) {
            actor_copySpriteLayer(s1 + 668, s3 + 668);
            actor_runVectorOp(1, 0, 0, 0, s1 + 692);
            s3 += 40;
            s1 += 40;
        }
        *(unsigned char **)(s0 + 1524) = s2;
        a = *(int *)(s0 + 220);
        if (!(a & 0x1e03c00)) goto c2;
        h = *(unsigned short *)(s0 + 1506);
        if (h & 0x8000) {
            a = h & 0x3f;
        } else {
c2:
            if (a & 0x1e08000) {
                a = *(int *)(side_getMemberActor(a) + 220);
            }
        }
        actor_initColorEffectState(s0 + 652, actor_getColorSlotBase(a));
        return;
    }
    actor_initCommonWork(0x10000, 48, s0);
    s0[1521] = 0;
    *(int *)(s0 + 144) = 0x40000000;
    *(int *)(s0 + 148) = 0x40000000;
    s0[140] = 0;
    *(short *)(s0 + 0) = 320;
    *(short *)(s0 + 2) = 240;
    *(int *)(s0 + 72) = 0;
    *(int *)(s0 + 76) = 0;
    s0[8] = 9;
    *(float *)(s0 + 4) = gfx_nextObjDepth(*(int *)(s0 + 220), s0[8]);
    s0[664] = 38;
    *(int *)(s0 + 164) = 0;
    *(char **)(s0 + 160) = g_3d0a18;
    *(int *)(s0 + 156) = 0;
    *(int *)(s0 + 180) = 0xffffff;
    *(int *)(s0 + 196) = 0;
    *(int *)(s0 + 184) = 0xffffff;
    *(int *)(s0 + 200) = 0;
    *(int *)(s0 + 188) = 0xffffff;
    *(int *)(s0 + 204) = 0;
    *(int *)(s0 + 192) = 0xffffff;
    *(int *)(s0 + 208) = 0;
    *(int *)(s0 + 172) = 0;
    s0[217] = 0;
    *(int *)(s0 + 168) = 1;
    actor_initSpriteLayer(s0 + 668);
    actor_initSpriteLayer(s0 + 708);
    actor_initSpriteLayer(s0 + 748);
    *(int *)(s0 + 1524) = 0;
}
