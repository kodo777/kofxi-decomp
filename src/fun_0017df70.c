#include "symbols.h"
#include "scene.h"
extern int pad_getSlotInput(int a, int b);
extern void actor_clearMoveVector(void *p);
extern void side_directorRequestNextPhase(void *p);

/* scene_GamePlayIntroCtrlTask 0x17DF70, 864 bytes */
void scene_GamePlayIntroCtrlTask(void *arg0)
{
    int i;
    int flags = 0;
    unsigned char *p;
    int id;
    int off;
    Side *s;
    unsigned char *pb;

    for (i = 0; i < 4; i++)
        flags = (flags | pad_getSlotInput(actor_getPadSlot(i), 2)) & 0xffff;
    p = *(unsigned char **)((char *)arg0 + 0x10);
    id = *p;
    off = id * sizeof(Side);
    s = (Side *)((char *)g_sides + off);
    pb = (unsigned char *)s;
    for (i = 0; i < 3; i++, pb++) {
        int *o = s->memberPtr[pb[0x28]];
        if (o != 0) {
            unsigned char *q = (unsigned char *)o[4];
            if (i != 0)
                q[0x8c] |= 0x3c;
            else
                q[0x8c] &= 0xc3;
        }
    }
    if ((unsigned short)flags & 0x1f00) {
        int *t;
        int j;
        Side *sd;
        int sw;
        t = &g_363e60[id * 3];
        j = 0;
        sd = &g_sides[id];
        sw = (unsigned char)id;
        for (; j < 3; j++, s = (Side *)((char *)s + 1), t++) {
            int *o = sd->memberPtr[s->b28];
            if (o != 0) {
                unsigned char *q = (unsigned char *)o[4];
                if (j != 0) {
                    *(short *)(q + 0xf2) = 0x57;
                    q[0xf6] = 5;
                } else {
                    *(short *)(q + 0xf2) = 0;
                    q[0xf6] = 2;
                }
                actor_clearMoveVector(q);
                *(short *)q = *t;
                *(short *)(q + 2) = 0x2a0;
                switch (sw) {
                case 0: q[0x8c] |= 2; break;
                case 1: q[0x8c] &= 0xfd; break;
                }
            }
        }
        *(unsigned short *)((char *)&g_sides[0].h12 + off) |= 2;
    }
    side_collectMemberStateRequests(p);
    if (*(unsigned short *)((char *)&g_sides[0].h12 + off) & 2) {
        unsigned char *c = (unsigned char *)&g_9bb838 + id;
        if (*c != 0) {
            if (g_9bb838 == 0xffff) {
                Side *s2;
                Side *b;
                Side *m;
                i = 0;
                s2 = &g_sides[id];
                b = s2;
                m = s2;
                for (; i < 3; i++, b = (Side *)((char *)b + 1), m = (Side *)((char *)m + 0x20)) {
                    if (s2->memberPtr[b->b28] != 0) {
                        if (i != 0) {
                            p[b->b28 + 10] = 5;
                            p[b->b28 + 0x10] = 0xff;
                        } else {
                            p[b->b28 + 10] = 2;
                            p[b->b28 + 0x10] = 0xff;
                        }
                        m->member[0].m18 = 0;
                        m->member[0].m19 = 0;
                    }
                }
                side_applyMemberStateRequests(p);
                side_directorRequestNextPhase(arg0);
                *(unsigned short *)((char *)&g_sides[0].h12 + off) = 0;
                stage_setSideFlag((unsigned char)id, 0);
                g_1d4d918 |= 2;
            }
        } else {
            *c = 0xff;
        }
    }
}
