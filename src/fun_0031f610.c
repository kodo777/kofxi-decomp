#include "symbols.h"
#include "camera.h"

/* Separate scalar views of g_cam members (0x9BDB20/22/24/28/2A). Through g_cam (struct members or casts of &g_cam) CW sinks
 * the constant stores above the scrollX store and loads g_stage.h late; with separate symbols it keeps the source order and
 * hoists both g_stage loads, as in the target (third struct pass, store-order permutation search). */
extern short g_9bdb20, g_9bdb22, g_9bdb28, g_9bdb2a;
extern float g_9bdb24;
extern void FUN_0031f4c0(void);

/* cam_resetScroll 0x31F610, 80 bytes */
void cam_resetScroll(void)
{
    g_9bdb20 = g_stage.halfW - 320;   /* g_cam.scrollX */
    g_9bdb22 = g_stage.h - 480;       /* g_cam.scrollY */
    g_9bdb24 = 1.0f;                  /* g_cam.scale */
    g_9bdb28 = 0;                     /* g_cam.s28 */
    g_9bdb2a = 0;                     /* g_cam.s2a */
    FUN_0031f4c0();
}
