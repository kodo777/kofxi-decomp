#include "symbols.h"

/* practice_initSettingsMenu 0x339930, 272 bytes */
#pragma push
#pragma opt_common_subs off
/* desc: Sets the practice settings cursor and menu state, saving a copy of the options when opened from the start. */
void practice_initSettingsMenu(int arg)
{
    if (arg != 0) {
        g_1dde8f0 = 12;
        g_1dde818 = 0;
    } else {
        g_1dde868 = g_practice.o0;
        g_1dde869 = g_practice.o1;
        g_1dde86a = g_practice.o2;
        g_1dde86b = g_practice.o3;
        g_1dde86c = g_practice.o4;
        g_1dde86d = g_practice.o5;
        g_1dde86e = g_practice.o6;
        g_1dde86f = g_practice.o7;
        g_1dde870 = g_practice.o8;
        g_1dde871 = g_practice.o9;
        g_1dde872 = g_practice.oA;
        g_1dde8f0 = 0;
        g_1dde818 = 0;
    }
    practice_clearInputPlayFlags();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    g_9e95c0 = 0;
}
#pragma pop
