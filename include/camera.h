/* Halfword block at 0x9BDB1A..0x9BDB4F (offsets in the comments are absolute) (docs/PASS-PLAN.md S2): camera scroll and cull rectangle, 640x480 view of a larger stage.
 * Offsets confirmed from matched code; the names are guesses from usage (likely), see the plan's table. */
#ifndef CAMERA_H
#define CAMERA_H
typedef struct CameraState {
    short top;                 /* 0x1A  y bound for objects (143280) */
    short left;                /* 0x1C  x lower bound (1432F0/1433C0) */
    short right;               /* 0x1E  x upper bound */
    volatile short scrollX;    /* 0x20  clamped to [0, stageW - 640] by 31FE00 */
    struct { volatile short v; } scrollY;   /* 0x22  clamped to [0, stageH - 480] by 31FE50 */
    char pad24[0x2C - 0x24];
    short cullTop;             /* 0x2C  1421F0 outcode bit 1 */
    short cullBottom;          /* 0x2E  outcode bit 2 */
    short cullLeft;            /* 0x30  outcode bit 4 (18BC20 uses +-32) */
    short cullRight;           /* 0x32  outcode bit 8 */
    char pad34[0x3C - 0x34];
    short scrollRangeX;        /* 0x3C  151AF0: (scroll - a) / a, guess */
    short scrollRangeY;        /* 0x3E */
    char pad40[0x4A - 0x40];
    short shakeOffset;         /* 0x4A  153520 subtracts it from o[0], guess */
} CameraState;
extern CameraState g_cam;     /* 0x9BDB1A = the first member (top) */
#endif
