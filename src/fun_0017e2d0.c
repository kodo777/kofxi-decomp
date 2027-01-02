#include "symbols.h"
#include "scene.h"
extern void side_directorRequestNextPhase(int a);
extern void side_getPointActor(int a);
extern int FUN_0018e400(int a, int b, int c);
extern void gfx_setMemberDepthRank(int a, int b);
extern short g_9bda30;

/* side_directorResultPose 0x17E2D0, 624 bytes */
/* desc: Side director phase that starts the end-of-round pose on the current member, depending on whether it is knocked out and
 * whether the side won. */
void side_directorResultPose(int a)
{
    unsigned char *t = *(unsigned char **)(a + 16);
    unsigned char id = *t;
    unsigned char *flag = (unsigned char *)&g_9bb838 + id;
    unsigned char *u;
    int i;
    unsigned short e;
    *flag = 0;
    u = *(unsigned char **)((char *)g_sides[id].w64[0] + 16);
    *(int *)(u + 0x494) = *(int *)(u + 0x494) & 0xF7FFFFFF;
    *(int *)(u + 0x270) = *(int *)(u + 0x270) & ~0x2600;
    side_collectMemberStateRequests(t);
    for (i = 0; i < g_sides[*t].b05; i++) {
        t[10 + i] = t[16 + i];
        t[16 + i] = 0xff;
    }
    side_applyMemberStateRequests(t);
    if (g_1d4d918 & 0x20) {
        if (u[0x4f0] & 0x80) {
            unsigned short h = *(unsigned short *)(u + 0xec);
            if (h >= 0x12b && h < 0x12e) {
                *flag = 0xff;
                side_applyMemberStateRequests(t);
                side_directorRequestNextPhase(a);
            }
        } else {
            if (*(unsigned short *)(u + 0xec) == 0 || g_9bda30 < 0) {
                unsigned char c;
                side_getPointActor(*(int *)(u + 0xdc));
                c = g_sides[id].b06 != 0;
                if (c) {
                    u[0x586] = 2;
                    *(unsigned short *)(u + 0xf2) = 0x106;
                    *(unsigned short *)(u + 0xf2) += (unsigned char)FUN_0018e400(2, *(volatile int *)(u + 0xdc), *(unsigned short *)(u + 0xea));
                    gfx_setMemberDepthRank(*(int *)(u + 0xdc), 0);
                } else {
                    u[0x586] = 3;
                    *(unsigned short *)(u + 0xf2) = 0x10a;
                    *(unsigned short *)(u + 0xf2) += (unsigned char)FUN_0018e400(3, *(volatile int *)(u + 0xdc), *(unsigned short *)(u + 0xea));
                }
                u[0xf6] = 0xff;
                t[(((*(unsigned *)(u + 0xdc)) & 0x30) >> 4) + 10] = 1;
                side_applyMemberStateRequests(t);
                side_directorRequestNextPhase(a);
            }
        }
    }
}
