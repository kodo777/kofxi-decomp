/* Context object behind the pointer at 0x1C09BF8 (g_menuCtx), shared by FUN_002039xx..FUN_002081xx (menu/UI code).
 * Merged from 14 per-file views (docs/PASS-PLAN.md S1): no offset has two types or sizes. Names: f<offset> = member at that offset,
 * confirmed = type and offset seen in matched code; the object's role (menu context) is a guess. Gaps are padding. */
#ifndef MENUCTX_H
#define MENUCTX_H

/* 0x824: cursor/sprite state, 0x90 bytes (the 0x8C member is the last one accessed) */
typedef struct MenuIn {
    short x;                 /* 0x00 */
    short y;                 /* 0x02 */
    char pad4[6];
    short pad_a;             /* 0x0A */
    short pad_c;             /* 0x0C */
    short xo;                /* 0x0E */
    short yo;                /* 0x10 */
    char pad12[0x30 - 0x12];
    unsigned char f30;       /* 0x30 (0x854) */
    unsigned char f31;       /* 0x31 */
    char pad32[0x3c - 0x32];
    short bx;                /* 0x3C (0x860) */
    short by;                /* 0x3E */
    int dx;                  /* 0x40 (0x864) */
    int dy;                  /* 0x44 */
    char pad48[0x8c - 0x48];
    unsigned char f8c;       /* 0x8C (0x8B0) */
} MenuIn;

typedef struct MenuCtx {
    int f0;   /* 0x0 */
    int f4;   /* 0x4 */
    int f8;   /* 0x8 */
    int fC;   /* 0xC */
    char pad10[0x14 - 0x10];
    int f14;   /* 0x14 */
    int f18;   /* 0x18 */
    int f1C;   /* 0x1C */
    int f20;   /* 0x20 */
    char pad24[0x30 - 0x24];
    int f30;   /* 0x30 */
    int f34;   /* 0x34 */
    int f38;   /* 0x38 */
    char pad3C[0x40 - 0x3C];
    int f40;   /* 0x40 */
    char pad44[0x54 - 0x44];
    int f54;   /* 0x54 */
    char pad58[0x5C - 0x58];
    int f5C;   /* 0x5C */
    char pad60[0x61 - 0x60];
    unsigned char f61;   /* 0x61 */
    char pad62[0x64 - 0x62];
    unsigned char f64;   /* 0x64 */
    unsigned char f65;   /* 0x65 */
    unsigned char f66;   /* 0x66 */
    unsigned char f67;   /* 0x67 */
    unsigned char f68;   /* 0x68 */
    char pad69[0x6C - 0x69];
    unsigned short f6C;   /* 0x6C */
    unsigned short f6E[16];   /* 0x6E palette (32 bytes) */
    unsigned char buf8E[0x400];   /* 0x8E */
    char pad48E[0x4F0 - 0x48E];
    unsigned char f4F0;   /* 0x4F0 */
    unsigned char f4F1;   /* 0x4F1 */
    char pad4F2[0x4F5 - 0x4F2];
    unsigned char f4F5;   /* 0x4F5 */
    unsigned char f4F6;   /* 0x4F6 */
    unsigned char f4F7;   /* 0x4F7 */
    unsigned char f4F8;   /* 0x4F8 */
    unsigned char f4F9;   /* 0x4F9 */
    unsigned char f4FA;   /* 0x4FA */
    unsigned char f4FB;   /* 0x4FB */
    unsigned char f4FC;   /* 0x4FC */
    unsigned char f4FD;   /* 0x4FD */
    unsigned char f4FE;   /* 0x4FE */
    unsigned char f4FF;   /* 0x4FF */
    unsigned char f500;   /* 0x500 */
    unsigned char f501;   /* 0x501 */
    unsigned char f502;   /* 0x502 */
    char pad503[0x504 - 0x503];
    unsigned short f504[16];   /* 0x504 */
    unsigned char tbl[0x300];   /* 0x524 */
    MenuIn in;   /* 0x824 */
    char pad8B4[0xA94 - 0x8B4];
    unsigned int fA94;   /* 0xA94 */
    char padA98[0xAD9 - 0xA98];
    unsigned char fAD9;   /* 0xAD9 */
    char padADA[0xADC - 0xADA];
    unsigned char fADC;   /* 0xADC */
    unsigned char fADD;   /* 0xADD */
    char padADE[0xB01 - 0xADE];
    unsigned char fB01;   /* 0xB01 */
    char padB02[0xB04 - 0xB02];
    unsigned char fB04;   /* 0xB04 */
    unsigned char fB05;   /* 0xB05 */
    char padB06[0xB29 - 0xB06];
    unsigned char fB29;   /* 0xB29 */
    char padB2A[0xB2C - 0xB2A];
    unsigned char fB2C;   /* 0xB2C */
    unsigned char fB2D;   /* 0xB2D */
} MenuCtx;

extern MenuCtx *g_menuCtx; /* 0x1C09BF8 */

#endif
