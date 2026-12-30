/* Fight HUD screen geometry (bss 0x9BC8A0..0x9BCEC0): where the director's HUD sprites were last drawn, in screen
   coordinates (camera view offset removed), read back by the HUD tasks of 0x18F8D0..0x193970 to place their own
   polygons and strings. FUN_0030f970 (fight start) clears all of it. */
#ifndef HUD_H
#define HUD_H

/* one corner of a HUD sprite on screen (12 bytes) */
typedef struct HudVec3 {
    float x;    /* 0x0 screen x (confirmed: sprite x - g_cam.viewLeft, FUN_00327240) */
    float y;    /* 0x4 screen y (confirmed: sprite y - g_cam.viewTop) */
    float z;    /* 0x8 depth; 0 = not drawn this frame (likely: hud_timerTask skips drawing) */
} HudVec3;

/* 0x9BC8A0: the timer sprite (director mode 0x119): its four corners [0..3] (FUN_00327240 writes them, FUN_0030f970
   clears them), [4].x/.y the position of the s_3642b0 state-3 sprite (FUN_00327240; read by hud_sideInfoTask).
   Size 0x3C up to g_9bc8dc (confirmed). */
extern HudVec3 g_9bc8a0[5];
extern short g_9bc8dc;    /* 0x9BC8DC the timer sprite's b1c (FUN_00327240) (guess: its frame) */

#endif
