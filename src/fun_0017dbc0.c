#include "symbols.h"
extern void side_getPointActor(int a);
extern int FUN_0018e400(int a, int b, unsigned short c);
extern void side_directorRequestNextPhase(int *a);

/* side_directorSetup 0x17DBC0, 848 bytes */
/* desc: First side director phase: places the team members, picks their starting animations and requests their states. */
void side_directorSetup(int *arg0)
{
    int s;
    int i;
    unsigned char *p;
    unsigned char *a;
    unsigned char *q;
    int *t;
    unsigned char *sb;
    int *m;

    p = *(unsigned char **)((char *)arg0 + 0x10);
    s = p[0];
    ((unsigned char *)&g_9bb838)[s] = 0;
    stage_setSideFlag(s, 3);
    i = 0;
    sb = (unsigned char *)&g_sides[s];
    q = sb;
    t = &g_363e60[s * 3];
    do {
        p[q[0x28] + 10] = 1;
        m = *(int **)(sb + (q[0x28] << 2) + 0x78);
        if (m) {
            a = (unsigned char *)m[4];
            side_getPointActor(*(int *)(a + 0xdc));
            if (g_settings.playStyle == 0) {
                if (i) {
                    a[0x586] = 1;
                    *(unsigned short *)(a + 0xf2) = 0x105;
                } else {
                    a[0x586] = 0;
                    *(unsigned short *)(a + 0xf2) = 0x100;
                    *(unsigned short *)(a + 0xf2) += (unsigned char)FUN_0018e400(0, *(int *)(a + 0xdc), *(unsigned short *)(a + 0xea));
                }
                *(short *)a = *t;
                *(short *)(a + 2) = 0x2a0;
            } else if (g_settings.playStyle == 2) {
                if (g_9bda00 == 0) {
                    if (i) {
                        a[0x586] = 1;
                        *(unsigned short *)(a + 0xf2) = 0x105;
                    } else {
                        a[0x586] = 0;
                        *(unsigned short *)(a + 0xf2) = 0x100;
                        *(unsigned short *)(a + 0xf2) += (unsigned char)FUN_0018e400(0, *(int *)(a + 0xdc), *(unsigned short *)(a + 0xea));
                    }
                    *(short *)a = *t;
                    *(short *)(a + 2) = 0x2a0;
                } else if (i) {
                    *(unsigned short *)(a + 0xf2) = 0x57;
                    a[0xf6] = 5;
                    *(short *)a = *t;
                    *(short *)(a + 2) = 0x2a0;
                } else {
                    a[0x586] = 0;
                    *(unsigned short *)(a + 0xf2) = 0x100;
                    *(unsigned short *)(a + 0xf2) += (unsigned char)FUN_0018e400(0, *(int *)(a + 0xdc), *(unsigned short *)(a + 0xea));
                    *(short *)a = *t;
                    *(short *)(a + 2) = 0x2a0;
                }
            } else if (g_settings.playStyle == 1 || g_settings.playStyle == 3) {
                if (i) {
                    *(unsigned short *)(a + 0xf2) = 0x57;
                    a[0xf6] = 5;
                    *(short *)a = *t;
                    *(short *)(a + 2) = 0x2a0;
                } else {
                    a[0x586] = 0;
                    *(unsigned short *)(a + 0xf2) = 0x100;
                    *(unsigned short *)(a + 0xf2) += (unsigned char)FUN_0018e400(0, *(int *)(a + 0xdc), *(unsigned short *)(a + 0xea));
                    *(short *)a = *t;
                    *(short *)(a + 2) = 0x2a0;
                }
            }
            *(short *)(a + 0x12) = *(short *)a;
            *(short *)(a + 0x14) = *(short *)(a + 2);
            switch (s) {
            case 0:
                a[0x8c] |= 2;
                break;
            case 1:
                a[0x8c] &= 0xfd;
                break;
            }
        }
        i++;
        q++;
        t++;
    } while (i < 3);
    side_applyMemberStateRequests(p);
    side_directorRequestNextPhase(arg0);
}
