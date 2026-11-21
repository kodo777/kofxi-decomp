/* NON-MATCHING best attempt: best 94.8%: only FUN_0018e400 arg order differs (target lhu a2,0xea then jal with lw a1,0xdc in slot; ours the reverse; a0=2 is CSEd with the sb 0x586 store, so a0 cannot fill the slot as it does in matched 0x17dbc0). Retry tried: temp d=dc after temp e (no change, scheduler reorders adjacent loads), d hoisted above the 0x586/0xf2 stores (95.3%, lw lands before the stores instead), comma form (e=ea, call) like 0x13cb60 (94.8%). Untried: volatile on the 0xdc load/struct type for u, different 0x586 store type, register vars */
#include "symbols.h"
#include "scene.h"

extern void FUN_0017d830(unsigned char *a);
extern void FUN_0017d950(unsigned char *a);
extern void FUN_0017dac0(int a);
extern void FUN_0018a010(int a);
extern unsigned FUN_0018e400(int a, unsigned b, unsigned short c);
extern void FUN_0012fe90(int a, int b);
extern short g_9bda30;

/* FUN_0017e2d0 0x17E2D0, 624 bytes */
void FUN_0017e2d0(int a)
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
    FUN_0017d830(t);
    for (i = 0; i < g_sides[*t].b05; i++) {
        t[10 + i] = t[16 + i];
        t[16 + i] = 0xff;
    }
    FUN_0017d950(t);
    if (g_1d4d918 & 0x20) {
        if (u[0x4f0] & 0x80) {
            unsigned short h = *(unsigned short *)(u + 0xec);
            if (h >= 0x12b && h < 0x12e) {
                *flag = 0xff;
                FUN_0017d950(t);
                FUN_0017dac0(a);
            }
        } else {
            if (*(unsigned short *)(u + 0xec) == 0 || g_9bda30 < 0) {
                unsigned char c;
                FUN_0018a010(*(int *)(u + 0xdc));
                c = g_sides[id].b06 != 0;
                if (c) {
                    u[0x586] = 2;
                    *(unsigned short *)(u + 0xf2) = 0x106;
                    *(unsigned short *)(u + 0xf2) += (e = *(unsigned short *)(u + 0xea), FUN_0018e400(2, *(int *)(u + 0xdc), e)) & 0xff;
                    FUN_0012fe90(*(int *)(u + 0xdc), 0);
                } else {
                    u[0x586] = 3;
                    *(unsigned short *)(u + 0xf2) = 0x10a;
                    *(unsigned short *)(u + 0xf2) += (e = *(unsigned short *)(u + 0xea), FUN_0018e400(3, *(int *)(u + 0xdc), e)) & 0xff;
                }
                u[0xf6] = 0xff;
                t[(((*(unsigned *)(u + 0xdc)) & 0x30) >> 4) + 10] = 1;
                FUN_0017d950(t);
                FUN_0017dac0(a);
            }
        }
    }
}
