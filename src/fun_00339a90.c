#include "symbols.h"

extern int FUN_001a3420(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void FUN_003392e0(void);
extern void FUN_00339d30(int);
extern void FUN_003383d0(int);
extern void FUN_0032fe70(void);
extern char s_404b90[];
extern void task_create(void (*)(void), char *, int, int, int);
#define G_SEL (*(int *)&g_1dde8e8)

/* FUN_00339a90 0x339A90, 336 bytes */
void FUN_00339a90(int arg0)
{
    int v;
    if (g_practice.o0 == 1) {
        v = FUN_001a3420(2, 2, 0) & 0xffff;
    } else {
        v = FUN_001a3420(g_9e9748, 0, 0) & 0xffff;
    }
    if (v & 0x2000) {
        if (G_SEL == 0) {
            FUN_0014e3f0(0x126, 0);
            scene_change(FUN_003383d0, arg0);
        } else {
            FUN_0014e3f0(0x126, 0);
            slots_resetGlobals();
            task_create(FUN_0032fe70, s_404b90, 0, 0, 0);
            FUN_00155ca0(arg0);
            g_1dde818 = 4;
        }
    } else if (v & 0x4000) {
        FUN_0014e3f0(0x13e, 0);
        scene_change(FUN_003383d0, arg0);
    } else if (v & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        G_SEL = !(G_SEL != 0);
    }
    FUN_003392e0();
    FUN_00339d30(0);
}
