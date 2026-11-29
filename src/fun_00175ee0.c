#include "symbols.h"

extern signed char g_92f338;
void debug_printfStub(int a0, const char *a1, ...);

/* scene_debugStageSelect 0x175EE0, 496 bytes */
/* desc: prints STAGE SELECT and stage names; pad changes the index */
void scene_debugStageSelect(void)
{
    unsigned short pad;

    gfx_setFadeColors(0, 0xffff00, 0);
    debug_printfStub(0x30002, s_3dd600);
    pad = pad_getButtons(0, 2);
    if (pad & 4) {
        g_92f338--;
        if (g_92f338 < 0) {
            g_92f338 = 8;
        }
    }
    if (pad & 8) {
        g_92f338++;
        if (g_92f338 > 8) {
            g_92f338 = 0;
        }
    }
    switch (g_92f338) {
    case 0: debug_printfStub(0x50004, s_3dd610); break;
    case 1: debug_printfStub(0x50004, s_3dd620); break;
    case 2: debug_printfStub(0x50004, s_3dd630); break;
    case 3: debug_printfStub(0x50004, s_3dd640); break;
    case 4: debug_printfStub(0x50004, s_3dd650); break;
    case 5: debug_printfStub(0x50004, s_3dd660); break;
    case 6: debug_printfStub(0x50004, s_3dd670); break;
    case 7: debug_printfStub(0x50004, s_3dd680); break;
    case 8: debug_printfStub(0x50004, s_3dd690); break;
    }
}
