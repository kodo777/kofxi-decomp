/* NON-MATCHING best attempt: best 94.8%: (was 92.1%) int id (raw lbu in s6) + switch/FUN_0031f460 via (unsigned char)id; off = id * sizeof(Side) stops CSE so &g_sides[id] is recomputed (+2.7%); loop3 member write is member[0].m18/m19 (0x164) via Side* b/m stepping 1/0x20 bytes, else-branch '*c = 0xff' last. Left: loop2 counter i in s1 vs target s2 (q in s1), increment order target i,s,t (try t++ in for-header, separate counter j, drop sw var), small scheduling of t/sd setup */
#include "symbols.h"
#include "scene.h"

extern int FUN_00171ab0(int a);
extern int FUN_00171b30(int a, int b);
extern void FUN_00160fd0(void *p);
extern void FUN_0017d830(unsigned char *p);
extern void FUN_0017d950(unsigned char *p);
extern void FUN_0017dac0(void *p);
extern void FUN_0031f460(int a, int b);

/* FUN_0017df70 0x17DF70, 864 bytes */
void FUN_0017df70(void *arg0)
{
    int i;
    int flags = 0;
    unsigned char *p;
    int id;
    int off;
    Side *s;
    unsigned char *pb;

    for (i = 0; i < 4; i++)
        flags = (flags | FUN_00171b30(FUN_00171ab0(i), 2)) & 0xffff;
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
        int *t = &g_363e60[id * 3];
        Side *sd = &g_sides[id];
        int sw = (unsigned char)id;
        for (i = 0; i < 3; i++, s = (Side *)((char *)s + 1)) {
            int *o = sd->memberPtr[s->b28];
            if (o != 0) {
                unsigned char *q = (unsigned char *)o[4];
                if (i != 0) {
                    *(short *)(q + 0xf2) = 0x57;
                    q[0xf6] = 5;
                } else {
                    *(short *)(q + 0xf2) = 0;
                    q[0xf6] = 2;
                }
                FUN_00160fd0(q);
                *(short *)q = *t;
                *(short *)(q + 2) = 0x2a0;
                switch (sw) {
                case 0: q[0x8c] |= 2; break;
                case 1: q[0x8c] &= 0xfd; break;
                }
            }
            t++;
        }
        *(unsigned short *)((char *)&g_sides[0].h12 + off) |= 2;
    }
    FUN_0017d830(p);
    if (*(unsigned short *)((char *)&g_sides[0].h12 + off) & 2) {
        unsigned char *c = (unsigned char *)&g_9bb838 + id;
        if (*c != 0) {
            if (g_9bb838 == 0xffff) {
                Side *s2 = &g_sides[id];
                Side *b = s2;
                Side *m = s2;
                for (i = 0; i < 3; i++, b = (Side *)((char *)b + 1), m = (Side *)((char *)m + 0x20)) {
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
                FUN_0017d950(p);
                FUN_0017dac0(arg0);
                *(unsigned short *)((char *)&g_sides[0].h12 + off) = 0;
                FUN_0031f460((unsigned char)id, 0);
                g_1d4d918 |= 2;
            }
        } else {
            *c = 0xff;
        }
    }
}
