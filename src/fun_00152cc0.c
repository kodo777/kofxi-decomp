#include "symbols.h"

/* stage_loadShadowParams 0x152CC0, 320 bytes */
/* desc: Loads the three per-stage values (mode, slope scale, alpha base) used by the floor shadow or reflection drawing, from the
 * parameter block or from built-in defaults. */
int stage_loadShadowParams(void)
{
    if (g_stageId < 9) {
        char *p = stage_getParamSection(3);
        unsigned short a;
        g_9b4530 = *(unsigned short *)(p + 12);
        a = *(unsigned short *)(p + 14);
        g_9b4534 = (float)((((unsigned int)a >> 8)) & 0xFF) / 100.0f;
        g_9b4538 = a;
    } else {
        switch (g_stageId - 9) {
        case 4:
            g_9b4530 = 3;
            g_9b4534 = 0.9f;
            g_9b4538 = 125;
            break;
        case 5:
            g_9b4530 = 1;
            g_9b4534 = 0.9f;
            g_9b4538 = 200;
            break;
        default:
            g_9b4530 = 1;
            g_9b4534 = 0.4f;
            g_9b4538 = 200;
            break;
        }
    }
    return 0;
}
