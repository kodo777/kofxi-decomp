/* NON-MATCHING best attempt: best 90.0%: #pragma opt_common_subs off lifts 88.7->90.0 (mult now before sh; still lui hi(g_1dde8c8) hoisted to slot 3, mult dest v1 vs a1, andi a0 vs daddu a0 for FUN_0033c3d0 arg). opt_propagation off is worse (80.4%, adds loop guard). Next: opt_common_subs off combined with source variants (k=g_1dde8c8 local, v unsigned int / int arg), or permuter */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define practice_inputPaletteOpenExit FUN_0033bb30_shared_h
#define practice_updateInputPalette FUN_0033d070_shared_h
#include "symbols.h"
#undef practice_inputPaletteOpenExit
#undef practice_updateInputPalette

extern unsigned char g_9e9730;
extern short g_1dde8a8;
extern char g_1dde888;
extern unsigned short g_3d33f0[];
extern int FUN_0033c3d0(int a);
extern void practice_inputPaletteOpenExit(int a);
extern void practice_updateInputPalette(int a);
extern void pause_setPage(void *a);

typedef struct ListEnt33ba50 {
    short pad0;
    unsigned short count;
    unsigned short v[1];
} ListEnt33ba50;

/* FUN_0033ba50 0x33BA50, 224 bytes */
#pragma push
#pragma opt_common_subs off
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
    pause_setPage((void *)practice_updateInputPalette);
    scene_change(practice_inputPaletteOpenExit, arg);
}
#pragma pop
