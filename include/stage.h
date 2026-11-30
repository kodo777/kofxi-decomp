/* Stage extents and bounds, halfwords at 0x92F100..0x92F11F (second struct pass, docs/PASS-PLAN.md).
 * Offsets and types confirmed from matched code (lhu/lh); w/h/halfW/halfH confirmed in PCSX2 (1536x704; 768/352).
 * The margins are the stage-relative twins of CameraState's screen-relative margins (camera.h). */
#ifndef STAGE_H
#define STAGE_H
typedef struct StageInfo {
    unsigned short w;          /* 0x00 stage width, 1536 (confirmed) */
    unsigned short h;          /* 0x02 stage height, 704 (confirmed) */
    unsigned short halfW;      /* 0x04 w / 2 (confirmed) */
    unsigned short halfH;      /* 0x06 h / 2 (confirmed) */
    unsigned short rangeX;     /* 0x08 scaled by (1 - g_92f130[idx][0]) in stage_calcParallaxPos/stage_getParallaxScroll: parallax range (guess) */
    unsigned short rangeY;     /* 0x0A same with g_92f134 (guess) */
    short outTop;              /* 0x0C y < outTop -> outcode 0x10 (stage_outcode), -h -> 0x1000 (stage_outcodeFar) (likely) */
    short outBottom;           /* 0x0E y > outBottom -> 0x20 / +h -> 0x2000 (likely) */
    short outLeft;             /* 0x10 x < outLeft -> 0x40 / -w -> 0x4000 (likely) */
    short outRight;            /* 0x12 x > outRight -> 0x80 / +w -> 0x8000 (likely) */
    char pad14[0x18 - 0x14];
    short marginTop;           /* 0x18 o->y = marginTop + dy when flag bit 0 (bullet_cmdSetScreenPos/bullet_cmdSetHomingTarget) (likely) */
    short marginBottom;        /* 0x1A h - 32 (PCSX2, confirmed) */
    short marginLeft;          /* 0x1C 32 (PCSX2, confirmed) */
    short marginRight;         /* 0x1E w - 32 = 1504 (PCSX2, confirmed) */
} StageInfo;

typedef char StageInfo_size_check[sizeof(StageInfo) == 0x20 ? 1 : -1];

extern StageInfo g_stage;      /* 0x92F100 */
#endif
