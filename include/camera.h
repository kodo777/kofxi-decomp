/* Halfword block at 0x9BDB18..0x9BDB4F, two symbols (offsets in the comments are absolute) (docs/PASS-PLAN.md S2): camera scroll and view rectangle, 640x480 view of a larger stage.
 * Offsets confirmed from matched code; names confirmed in PCSX2 on 2026-11-02 (stage 1536x704) unless marked. */
#ifndef CAMERA_H
#define CAMERA_H
/* Bounds 32 px inside the view (0x9BDB18..0x9BDB1F), a symbol of its own: code that reads the camera (0x153930) addresses
 * it from 0x9BDB20, so the bounds before it are a separate object (split 2026-12-27). */
typedef struct CamBounds {
    short top;                 /* 0x18  y-top bound paired with bottom by a flag bit in bullet_cmdPlaceOnScreen/bullet_cmdSetHomingTarget (top + dy vs bottom - dy); PCSX2: follows scrollY (224 -> 198 in a jump). */
    short bottom;              /* 0x1A  scrollY + 448 = view bottom - 32 (143280); alt set 0x92F11A = stageH - 32 */
    short left;                /* 0x1C  scrollX + 32 (1432F0/1433C0); alt 0x92F11C = 32 */
    short right;               /* 0x1E  scrollX + 608 = view right - 32; alt 0x92F11E = stageW - 32 */
} CamBounds;
extern CamBounds g_camBounds;   /* 0x9BDB18 */

typedef struct CameraState {
    volatile short scrollX;    /* 0x20  clamped to [0, stageW - 640] by 31FE00 (confirmed) */
    struct { volatile short v; } scrollY;   /* 0x22  clamped to [0, stageH - 480] by 31FE50; y-down (confirmed) */
    float scale;               /* 0x24 float, = 1.0f in cam_resetScroll (parked), constant 1.0 in PCSX2 (zoom/scale?, guess) */
    short s28;                 /* 0x28 = 2 * p[0] in bullet_cmdSetCamPair28 (confirmed short, meaning unknown) */
    short s2a;                 /* 0x2A = 2 * p[1] in bullet_cmdSetCamPair28 (confirmed short, meaning unknown) */
    short viewTop;             /* 0x2C  = scrollY (1421F0 outcode bit 1) */
    short viewBottom;          /* 0x2E  = scrollY + 480 (outcode bit 2) */
    short viewLeft;            /* 0x30  = scrollX (outcode bit 4; 18BC20 uses +-32) */
    short viewRight;           /* 0x32  = scrollX + 640 (outcode bit 8) */
    char pad34[0x3C - 0x34];
    short homeX;               /* 0x3C  constant (W-640)/2; 151AF0: (scroll - home) / home = camera offset from home, -1..+1 */
    short homeY;               /* 0x3E  constant H-480 */
    short s40;                 /* 0x40  short (was the separate symbol g_cam.s40; meaning unknown) */
    char pad42[0x4A - 0x42];
    short unk_4A;              /* 0x4A  153520 subtracts it from o[0]; NOT the landing shake (PCSX2: unchanged during it), purpose unknown */
} CameraState;
extern CameraState g_cam;     /* 0x9BDB20 (0x9BDB18 with the bounds until 2026-12-27; rebased from 0x9BDB1A in the third pass) */
#endif
