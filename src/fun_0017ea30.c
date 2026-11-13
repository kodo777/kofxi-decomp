#include "symbols.h"
#include "scene.h"

extern void FUN_00180070(void *p);
extern int FUN_00162030(int);
extern void FUN_001732c0(int a, int b);
extern int FUN_0031f460(int idx, int val);
extern void FUN_001681a0(void *p, int idx);
extern unsigned short FUN_0018ade0(int a);
extern void side_setH12(int a, unsigned short v);
extern int FUN_00189ef0(int a);
extern char g_9b4070[];
extern unsigned char g_9b4078[];
extern int g_9b407c[];

/* FUN_0017ea30 0x17EA30, 544 bytes */
void FUN_0017ea30(char *p)
{
    int idx;
    unsigned short t;
    char *a;
    unsigned char *v;

    FUN_00180070(p);
    *(unsigned char *)(p + 0x8c) &= 0x3f;
    FUN_00162030(*(int *)(p + 0xdc));
    FUN_001732c0((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 16);
    FUN_0031f460((*(unsigned *)(p + 0xdc) & 0xc) >> 2, 0);
    if (!(*(unsigned *)(p + 0x494) & 1)) {
        FUN_001681a0(p, 0);
        FUN_001681a0(p, 1);
    }
    t = FUN_0018ade0(*(int *)(p + 0xdc));
    t = t | 0x10;
    side_setH12(*(int *)(p + 0xdc), t & 0xdfdf);
    idx = (*(unsigned *)(p + 0xdc) & 0xc) >> 2;
    a = &g_9b4070[idx];
    if (*a != 0 || g_9b4078[idx * 0x24] != 0) {
        *a = 0;
        g_9b4078[((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x24] = 0;
        *(int *)((char *)g_9b407c + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x24) = 0;
        FUN_0015c870(0x34, FUN_00189f20(*(unsigned *)(p + 0xdc)), 0, 0);
    }
    v = (unsigned char *)FUN_00189ef0((*(unsigned *)(p + 0xdc) & 0xc) >> 2);
    if (v != 0) {
        v[0x16] &= 0xfc;
    }
    ((unsigned char *)((char *)&g_sides[0].member[0].m18 + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x248))[((*(unsigned *)(p + 0xdc) & 0x30) >> 4) * 0x20] = 0;
    ((unsigned char *)((char *)&g_sides[0].member[0].m19 + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x248))[((*(unsigned *)(p + 0xdc) & 0x30) >> 4) * 0x20] = 0;
    *(short *)(p + 0x39a) = 0;
    *(short *)(p + 0x39c) = 0;
}
