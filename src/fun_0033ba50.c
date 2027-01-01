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


/* practice_inputPaletteOpenTask 0x33BA50, 224 bytes */
#pragma push
#pragma opt_common_subs off
/* desc: Task that opens the practice input palette directly: finds the button of the input entry at the cursor and makes the
 * palette the pause page. */
void practice_inputPaletteOpenTask(int arg)
{
    int i;
    int v;
    unsigned short *p;

    /* the list is reached by byte offset: with g_9e8b10[g_9e9730] the data field's +4 moves into the base address */
    v = ((InputList *)((char *)g_9e8b10 + g_9e9730 * 0x4B4))->data[g_1dde8c8];
    i = 0;
    g_1dde8a8 = i;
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
