/* NON-MATCHING best attempt: best 67.2%: struct-pass retry (6 checks): all five stores through ONE 4-aligned base symbol (g_9bdb18 + 0x08/0x10/0x0c/0x0a/0x12, non-volatile) keep the target's source store order (39.7% -> 67.2%); through g_cam (2-aligned base 0x9BDB1A) the float store at 0x24 became swl/swr, so the camera struct is 4-aligned and likely starts at 0x9BDB18 (evidence for the open PASS-PLAN question). Left: target loads g_stage.h before the first store (ours after the scrollX store); int w/h locals first made it worse (56%) */
#include "symbols.h"
#include "camera.h"

extern void FUN_0031f4c0(void);
extern float g_9bdb24;

/* FUN_0031f610 0x31F610, 80 bytes */
void FUN_0031f610(void)
{
    *(short *)((char *)&g_9bdb18 + 0x08) = g_stage.halfW - 320;   /* scrollX */
    *(short *)((char *)&g_9bdb18 + 0x10) = 0;      /* 0x9BDB28 */
    *(float *)((char *)&g_9bdb18 + 0x0c) = 1.0f;   /* 0x9BDB24 */
    *(short *)((char *)&g_9bdb18 + 0x0a) = g_stage.h - 480;       /* scrollY */
    *(short *)((char *)&g_9bdb18 + 0x12) = 0;      /* 0x9BDB2A */
    FUN_0031f4c0();
}
