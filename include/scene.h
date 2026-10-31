/* Scene and per-side state in bss 0x9BD9A0..0x9BE470.
 *
 * Layout rule used here (see docs/MATCHING-TIPS.md): every separately declared CodeWarrior bss global sits in its own
 * 8-byte-aligned slot. 0x9BD9A0..0x9BDB10 is a run of such slots (g_sceneId 0x9BDAB0, g_prevSceneId 0x9BDAA8,
 * g_9bd9d0, g_9bdad8, g_9bdae0, g_9bdb00, ...), each holding one byte/halfword: those were separate globals in the
 * original and stay scalars (declared in src/symbols.h). Aggregates are only the slots holding more than one
 * accessed element:
 *   0x9BDA58  per-side bytes (g_9bda58[i] |= 1/2 in FUN_0017c0a0)                       confirmed array
 *   0x9BDB50  4 x 0x248-byte per-side records (Side g_sides[4])                          confirmed stride
 * Member confidence: confirmed = type and offset seen in matched code and asm, likely = offset/type from the asm only,
 * guess = meaning inferred. Unknown ranges are padding. */
#ifndef SCENE_H
#define SCENE_H

/* 0x9BDA58: per-side result bits. FUN_0017c0a0 sets bit 1 (FUN_0017c330(side.i44) < 10) or bit 2 (FUN_0017c410(side.h14) < 10);
 * several scene inits clear [0] and [1]. Index is the side (< g_9bdaa0). 2 elements accessed directly (confirmed). */
extern unsigned char g_9bda58[];

/* One member of a side's team, 0x20 bytes, 3 of them at Side+0x14C (offsets 0x14C/0x16C/0x18C, ... seen in the asm). */
typedef struct SideMember {
    unsigned char m00;         /* 0x00 likely u8 */
    unsigned char m01;         /* 0x01 lbu/sb (likely) */
    unsigned char pad02[2];
    unsigned char charaId;     /* 0x04 lbu; compared with character ids 30, 47 by FUN_00131e40 (likely) */
    unsigned char m05;         /* 0x05 likely */
    unsigned char m06;         /* 0x06 likely */
    unsigned char pad07;
    short         s08;         /* 0x08 read as short by FUN_0018a210 (confirmed) */
    unsigned char pad0a[6];
    unsigned char m10;         /* 0x10 lbu (likely) */
    unsigned char pad11[7];
    unsigned char m18;         /* 0x18 likely u8 */
    unsigned char m19;         /* 0x19 likely u8 */
    unsigned char pad1a[6];
} SideMember;

typedef struct SideVec { short a, b, c; } SideVec;

/* 0x9BDB50: per-side record, 0x248 bytes, 4 of them (loops run i < g_9bdaa0, which scene_ModeSetup sets to 2). */
typedef struct Side {
    unsigned char b00;         /* 0x000 */
    unsigned char b01;         /* 0x001 = 0 or 0xFF depending on g_settings.playStyle (FUN_00137130, likely) */
    unsigned char b02;         /* 0x002 cleared by FUN_00137130 (likely) */
    unsigned char b03;         /* 0x003 lbu (likely) */
    unsigned char b04;         /* 0x004 sb (likely) */
    unsigned char b05;         /* 0x005 lbu (likely) */
    unsigned char b06;         /* 0x006 sb/lbu (likely) */
    unsigned char b07;         /* 0x007 most-used base after 0x000 (likely u8) */
    unsigned char b08;         /* 0x008 */
    unsigned char b09;         /* 0x009 lbu (likely) */
    unsigned char b0a;         /* 0x00A cleared by FUN_001a0400 / FUN_001a0910 (confirmed) */
    unsigned char pad0b[0x12 - 0x0b];
    unsigned short h12;        /* 0x012 lhu/sh (likely) */
    unsigned short h14;        /* 0x014 passed to FUN_0017c410 in endless mode (confirmed) */
    unsigned short h16;        /* 0x016 sh (likely) */
    unsigned char pad18[0x24 - 0x18];
    unsigned short h24;        /* 0x024 lhu/sh counter, ++ by FUN_001a0e00 when b01 == arg (likely) */
    unsigned short h26;        /* 0x026 lhu/sh counter, ++ otherwise (likely) */
    unsigned char b28, b29, b2a, b2b; /* 0x028..0x02B lbu/sb (likely) */
    unsigned char b2c;         /* 0x02C lbu/sb (likely) */
    unsigned char pad2d[0x38 - 0x2d];
    int           i38;         /* 0x038 lw/sw (likely) */
    int           i3c;         /* 0x03C lw/sw (likely) */
    unsigned char pad40[0x44 - 0x40];
    int           i44;         /* 0x044 passed to FUN_0017c330 (confirmed) */
    unsigned char pad48[0x50 - 0x48];
    unsigned char b50;         /* 0x050 bit 1 copied to g_4158a0[side] by FUN_00134660 (confirmed) */
    unsigned char pad51[0x64 - 0x51];
    int           w64[3];      /* 0x064 cleared by FUN_0033a5f0 (confirmed int) */
    unsigned char pad70[0x78 - 0x70];
    int          *memberPtr[3];/* 0x078 one per member, returned by FUN_00189f20 (confirmed) */
    unsigned char pad84[0x14c - 0x84];   /* 0x090..0x11C and 0x140..0x148 are ints cleared by FUN_0033a5f0 */
    SideMember    member[3];   /* 0x14C (confirmed stride 0x20) */
    SideVec       vec[6];      /* 0x1AC cleared by FUN_0019fe60 (confirmed) */
    unsigned char pad1d0[0x248 - 0x1d0];
} Side;

typedef char Side_size_check[sizeof(Side) == 0x248 ? 1 : -1];

extern Side g_sides[4];        /* 0x9BDB50 */

#endif
