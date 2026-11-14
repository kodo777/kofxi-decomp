/* NON-MATCHING best attempt: best 92.1%: remaining diff is s0/s6 register choice (target keeps raw id in s6 and computes sd=&g_sides[id] separately from the hoisted switch copy s0=id&0xff; ours indexes with s0) and loop-counter/q register order s1/s2; flags as int masked 0xffff, h12 via (char*)&g_sides[0].h12+off, loop1 pb ptr, loop2 s++ all matched */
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
    unsigned char id;
    int off;
    Side *s;
    unsigned char *pb;

    for (i = 0; i < 4; i++)
        flags = (flags | FUN_00171b30(FUN_00171ab0(i), 2)) & 0xffff;
    p = *(unsigned char **)((char *)arg0 + 0x10);
    id = *p;
    off = id * 0x248;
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
        int sw = id & 0xff;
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
        if (*c == 0) {
            *c = 0xff;
        } else if (g_9bb838 == 0xffff) {
            Side *s2 = &g_sides[id];
            for (i = 0; i < 3; i++) {
                if (s2->memberPtr[(&s2->b28)[i]] != 0) {
                    if (i != 0) {
                        p[(&s2->b28)[i] + 10] = 5;
                        p[(&s2->b28)[i] + 0x10] = 0xff;
                    } else {
                        p[(&s2->b28)[i] + 10] = 2;
                        p[(&s2->b28)[i] + 0x10] = 0xff;
                    }
                    s2->member[i].m00 = 0;
                    s2->member[i].m01 = 0;
                }
            }
            FUN_0017d950(p);
            FUN_0017dac0(arg0);
            *(unsigned short *)((char *)&g_sides[0].h12 + off) = 0;
            FUN_0031f460(id & 0xff, 0);
            g_1d4d918 |= 2;
        }
    }
}
