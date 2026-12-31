/* Fight HUD screen geometry (bss 0x9BC8A0..0x9BCEC0): where the director's HUD sprites were last drawn, in screen
   coordinates (camera view offset removed), read back by the HUD tasks of 0x18F8D0..0x193970 to place their own
   polygons and strings. scene_GamePlayFightStartLoop (fight start) clears all of it. */
#ifndef HUD_H
#define HUD_H

/* one corner of a HUD sprite on screen (12 bytes) */
typedef struct HudVec3 {
    float x;    /* 0x0 screen x (confirmed: sprite x - g_cam.viewLeft, FUN_00327240) */
    float y;    /* 0x4 screen y (confirmed: sprite y - g_cam.viewTop) */
    float z;    /* 0x8 depth; 0 = not drawn this frame (likely: hud_timerTask skips drawing) */
} HudVec3;

/* 0x9BC8A0: the timer sprite (director mode 0x119): its four corners [0..3] (FUN_00327240 writes them, scene_GamePlayFightStartLoop
   clears them), [4].x/.y the position of the s_3642b0 state-3 sprite (FUN_00327240; read by hud_sideInfoTask).
   Size 0x3C up to g_9bc8dc (confirmed). */
extern HudVec3 g_9bc8a0[5];
extern short g_9bc8dc;    /* 0x9BC8DC the timer sprite's b1c (FUN_00327240) (guess: its frame) */

/* a HUD gauge sprite's screen quad (0x40 bytes): v[0] top-left (x, y, depth), v[1].y the bottom, v[2].x the right end
   (hud_drawPowerGaugeBar/hud_drawSkillGaugeBar/hud_drawStunGaugeBar/hud_drawMemberHealthBar span their bar polygons over x = v[0].x .. v[2].x,
   y = v[0].y .. v[1].y at depth v[0].z) (likely). */
typedef struct HudQuad {
    HudVec3 v[4];             /* 0x00 corners (scene_GamePlayFightStartLoop clears all four) (confirmed layout) */
    float unk30[3];           /* 0x30 not read by any matched unit */
    unsigned short alpha;     /* 0x3C << 24 = the polygon colour's alpha (confirmed: director_drawShape stores the sprite's
                                 alpha byte; hud_drawPowerGaugeBar lhu; hud_drawMemberHealthBar reads its low byte with lbu) */
} HudQuad;

/* the stun gauge's quad (0x38 bytes): corners as HudQuad, then the blink state hud_drawStunGaugeBar keeps */
typedef struct HudStunQuad {
    HudVec3 v[4];             /* 0x00 corners, as HudQuad.v */
    short alpha;              /* 0x30 as HudQuad.alpha (likely: director_drawShape stores the sprite's alpha byte here) */
    short blinkTimer;         /* 0x32 ++ every frame while flashing, bit 2 selects the colour (confirmed: hud_drawStunGaugeBar) */
    unsigned char flashing;   /* 0x34 1 when the stun value drops below 29, 0 from 37 up (confirmed: hud_drawStunGaugeBar) */
} HudStunQuad;

extern HudStunQuad g_bc11_0[4];   /* 0x9BC8E0 per side: the stun gauge (hud_drawStunGaugeBar) (likely); 0x38 * 4 up to g_bc7_0 */
/* per side: the power gauge [0] (hud_drawPowerGaugeBar) and the skill gauge [1] (hud_drawSkillGaugeBar) (likely) */
typedef struct HudSideGauges {
    HudQuad gauge[2];         /* 0x00 */
} HudSideGauges;

/* per side: one bar per team member, drawn by hud_drawMemberHealthBar (likely) */
typedef struct HudSideBars {
    HudQuad member[3];        /* 0x00 */
} HudSideBars;

extern HudSideGauges g_bc7_0[4]; /* 0x9BC9C0, 0x200 bytes up to g_bc1_0 */
extern HudSideBars g_bc1_0[4];   /* 0x9BCBC0, 0x300 bytes up to g_9bcec0 */

/* 0x9BDA60 the round clock (10 bytes): hud_timerTask counts it down while the round runs (g_1d4d918 & 4) and copies the
   seconds to g_415c60; set up by scene_GamePlayFightSetup/scene_GamePlayPracticeNextRound at round start (99 s, framesPerSec by the speed option,
   -1 = no time limit) */
typedef struct RoundClock {
    short seconds;        /* 0x0 seconds left; at <= 10 the timer blinks (confirmed: hud_timerTask) */
    short frames;         /* 0x2 frames left in this second, < 0 = clock stopped (confirmed: hud_timerTask) */
    short framesPerSec;   /* 0x4 reload value of frames: 54..134 by option, -1 none (confirmed) */
    short prevSeconds;    /* 0x6 seconds at the start of the frame (confirmed: hud_timerTask restarts its animation
                             when they differ) */
    short frameCount;     /* 0x8 frames run while the clock is counting (confirmed: ++ in hud_timerTask; FUN_0019ef10
                             tests < 10801) */
} RoundClock;
extern RoundClock g_9bda60;

/* Work areas of the fight HUD tasks scene_GamePlayFightStartLoop creates (task_create sizes). */

/* 3 bytes: the director-control tasks (scene_GamePlayStartCtrlTask, hud_sideMessageTask, FUN_00191d00,
   hud_koMessageTask, hud_roundWinnerTask, hud_hitComboTask) */
typedef struct HudCtrlWork {
    unsigned char side;       /* 0x0 the side (hud_sideMessageTask, hud_hitComboTask) (confirmed) */
    unsigned char state;      /* 0x1 step of the task's switch (confirmed) */
    unsigned char ctrlId;     /* 0x2 the director control the task waits for (confirmed: director_isCtrlDone(ctrlId, 2)) */
} HudCtrlWork;

/* 0xBC bytes: hud_timerTask (TIMER) and hud_hpBarCtrlTask (HPBAR) */
typedef struct HudPanelWork {
    char unk00[8];            /* 0x00 */
    int side;                 /* 0x08 the side (hud_hpBarCtrlTask; 0 for the timer) (confirmed) */
    int i0c;                  /* 0x0C = -1 at creation */
    unsigned short angle;     /* 0x10 the timer sprite's rotation (confirmed: hud_timerTask) */
    char pad12[2];            /* 0x12 */
    short offX;               /* 0x14 256 timer, -296 / 640 the hp bars (guess: x offset) */
    short offY;               /* 0x16 -128 timer (moved by +4 up to 0 each frame: slide-in), 16 hp bars (likely) */
    float z;                  /* 0x18 14.0 timer, 14.95 hp bars (guess: depth) */
    char unk1c[0x9C];         /* 0x1C */
    unsigned char state;      /* 0xB8 step of the task's switch (confirmed) */
    unsigned char ctrlId;     /* 0xB9 the director control started / waited for (confirmed: hud_hpBarCtrlTask) */
    signed char blink;        /* 0xBA ++ while the timer blinks, bit 2 shows it (confirmed: hud_timerTask, lb) */
} HudPanelWork;

/* 0x14 bytes: hud_stockCtrlTask, one per side */
typedef struct HudStockWork {
    unsigned char side;       /* 0x00 (confirmed) */
    unsigned char state;      /* 0x01 the power stock controls' step (confirmed) */
    unsigned char powerState; /* 0x02 = 0x10 when the stock count changes (likely) */
    unsigned char skillState; /* 0x03 the skill gauge controls' step (likely) */
    unsigned char unk4;       /* 0x04 */
    unsigned char ctrl5;      /* 0x05 director control ids in use, 255 = none (likely) */
    unsigned char ctrl6;      /* 0x06 */
    unsigned char ctrl7;      /* 0x07 */
    unsigned char ctrl8;      /* 0x08 */
    char pad9[3];             /* 0x09 */
    int powerStocks;          /* 0x0C Side.i38 / 112 last seen (confirmed) */
    int skillStocks;          /* 0x10 Side.i3c / 112 (confirmed) */
} HudStockWork;

#endif
