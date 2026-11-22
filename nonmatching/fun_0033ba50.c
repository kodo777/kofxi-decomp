/* NON-MATCHING best attempt: best 88.7%: only prologue scheduling differs (target: lui/lw g_1dde8c8 late then mult then sh g_1dde8a8; ours hoists lui hi(g_1dde8c8) to slot 5 and mult/sh before lw). Tried (parked tier): LIST-pointer local like FUN_0033d070 (worse, base add order flips), inline ((ListEnt*)(&g_9e8b10+idx*0x4B4))->v[k] with store after load, volatile casts on the g_1dde8c8 load and g_1dde8a8 store: all unchanged 88.7%. Likely permuter/reg-alloc territory */
#include "symbols.h"

extern unsigned char g_9e9730;
extern short g_1dde8a8;
extern char g_1dde888;
extern unsigned short g_3d33f0[];
extern int FUN_0033c3d0(int a);
extern void FUN_0033bb30(int a);
extern void FUN_0033d070(int a);
extern void FUN_003059e0(void *a);

typedef struct ListEnt33ba50 {
    short pad0;
    unsigned short count;
    unsigned short v[1];
} ListEnt33ba50;

/* FUN_0033ba50 0x33BA50, 224 bytes */
void FUN_0033ba50(int arg)
{
    int i;
    unsigned short v;
    unsigned short *p;

    v = ((ListEnt33ba50 *)(&g_9e8b10 + g_9e9730 * 0x4B4))->v[*(volatile int *)&g_1dde8c8];
    *(volatile short *)&g_1dde8a8 = 0;
    i = 0;
    if (v != 0 && FUN_0033c3d0(v) == 0) {
        p = g_3d33f0;
        for (; i < 15; i++, p++) {
            if ((v & 0xffff) & *p)
                break;
        }
    }
    g_1dde8a8 = i;
    g_1dde888 = 0;
    FUN_003059e0((void *)FUN_0033d070);
    scene_change(FUN_0033bb30, arg);
}
