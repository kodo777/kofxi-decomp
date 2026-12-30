/* Scene and per-side state in bss 0x9BD9A0..0x9BE470.
 *
 * Layout rule used here (see docs/MATCHING-TIPS.md): every separately declared CodeWarrior bss global sits in its own
 * 8-byte-aligned slot. 0x9BD9A0..0x9BDB10 is a run of such slots (g_sceneId 0x9BDAB0, g_prevSceneId 0x9BDAA8,
 * g_9bd9d0, g_9bdad8, g_9bdae0, g_9bdb00, ...), each holding one byte/halfword: those were separate globals in the
 * original and stay scalars (declared in src/symbols.h). Aggregates are only the slots holding more than one
 * accessed element:
 *   0x9BDA58  per-side bytes (g_9bda58[i] |= 1/2 in scene_NameEntryInit)                       confirmed array
 *   0x9BDB50  4 x 0x248-byte per-side records (Side g_sides[4])                          confirmed stride
 * Member confidence: confirmed = type and offset seen in matched code and asm, likely = offset/type from the asm only,
 * guess = meaning inferred. Unknown ranges are padding. */
#ifndef SCENE_H
#define SCENE_H

/* 0x9BDA58: per-side result bits. scene_NameEntryInit sets bit 1 (menu_findScoreRank(side.i44) < 10) or bit 2 (menu_findStreakRank(side.h14) < 10);
 * several scene inits clear [0] and [1]. Index is the side (< g_9bdaa0). 2 elements accessed directly (confirmed). */
extern unsigned char g_9bda58[];

/* One member of a side's team, 0x20 bytes, 3 of them at Side+0x14C (offsets 0x14C/0x16C/0x18C, ... seen in the asm). */
typedef struct SideMember {
    unsigned char m00;         /* 0x00 likely u8 */
    unsigned char m01;         /* 0x01 lbu/sb (likely) */
    unsigned char pad02[2];
    unsigned char charaId;     /* 0x04 lbu; compared with character ids 30, 47 by menu_isCharaUnavailable (likely) */
    unsigned char m05;         /* 0x05 likely */
    unsigned char m06;         /* 0x06 likely */
    unsigned char pad07;
    short         s08;         /* 0x08 read as short by actor_getHealth (confirmed); = 0x70 with s0a in practice_resetMemberHealth when >= 0 */
    short         s0a;         /* 0x0A sh 0x70 by practice_resetMemberHealth (confirmed short) */
    short         stunGauge;   /* 0x0C was s0c: stun gauge (empty -> dizzy, +0x4F0 bit 0x40; refilled to 0x70); += damage-like delta, clamped at 0 (then Side.flags0c |= 0x40) in actor_applyStunDamage (confirmed short) */
    short         guardGauge;  /* 0x0E was s0e: guard gauge (empty while guarding -> guard crush, +0x4F0 bit 0x20; refilled to 0x70); = -1 by practice_applyGuardOption/practice_resetMemberSubValues (confirmed short) */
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
    unsigned char b01;         /* 0x001 = 0 or 0xFF depending on g_settings.playStyle (side_resetTeamWithChara, likely) */
    unsigned char b02;         /* 0x002 cleared by side_resetTeamWithChara (likely) */
    unsigned char b03;         /* 0x003 lbu (likely) */
    unsigned char b04;         /* 0x004 sb (likely) */
    unsigned char b05;         /* 0x005 lbu (likely) */
    unsigned char b06;         /* 0x006 sb/lbu (likely) */
    unsigned char b07;         /* 0x007 most-used base after 0x000 (likely u8) */
    unsigned char b08;         /* 0x008 */
    unsigned char b09;         /* 0x009 lbu (likely) */
    unsigned char b0a;         /* 0x00A cleared by side_clearSlot / side_deactivateAll (confirmed) */
    unsigned char pad0b;
    unsigned int  flags0c;     /* 0x00C flag word: |= 0x40 in actor_applyStunDamage, bits 8/0x10/0x100 tested in parked 0x355740/0x3558B0/0x3555C0 (confirmed u32) */
    unsigned char pad10[0x12 - 0x10];
    unsigned short h12;        /* 0x012 lhu/sh (likely) */
    unsigned short h14;        /* 0x014 passed to menu_findStreakRank in endless mode (confirmed) */
    unsigned short h16;        /* 0x016 sh (likely) */
    unsigned char pad18[0x1c - 0x18];
    unsigned short h1c, h1e, h20, h22; /* 0x01C..0x022 sh, cleared by challenge_resetForRestart */
    unsigned short h24;        /* 0x024 lhu/sh counter, ++ by side_countMemberKo when b01 == arg (likely) */
    unsigned short h26;        /* 0x026 lhu/sh counter, ++ otherwise (likely) */
    unsigned char b28, b29, b2a, b2b; /* 0x028..0x02B lbu/sb (likely) */
    unsigned char b2c;         /* 0x02C lbu/sb (likely) */
    unsigned char pad2d;
    short         h2e;         /* 0x02E lh, <= 0 tested by FUN_0018b420; = 1200 by actor_enterState20000SideRefill (confirmed short) */
    short         h30[3];      /* 0x030 one short per member, indexed by b03 (current member?) in com_checkMemberValueCond, > 0 tested (confirmed short, meaning guess) */
    short         h36;         /* 0x036 = 600 by actor_enterStateC000 / actor_enterStateFlag10000000 / actor_recoverReserveHealth (confirmed short, meaning unknown) */
    int           i38;         /* 0x038 lw/sw; power gauge? 560 = 5 x 112 set by practice_applyGaugeMode, com_checkGaugeCond compares with (n+1)*112 for n < 5 (guess) */
    int           i3c;         /* 0x03C lw/sw; skill gauge? 224 = 2 x 112 (same functions, n >= 5) (guess) */
    unsigned char b40;         /* 0x040 lbu/sb, ++ with i38 carry on (b40 & 3) == 3 by hud_stockCtrlTask (likely) */
    unsigned char pad41[0x44 - 0x41];
    int           i44;        /* 0x044 passed to menu_findScoreRank (confirmed) */
    int           i48;         /* 0x048 sum written by hud_hitComboTask (guess) */
    int           i4c;         /* 0x04C lw/sw; += g_9bda90[side] when bit side of g_9bdb00 is set, copied to i44 by scene_GamePlayFightSetup (confirmed int) */
    unsigned char b50;         /* 0x050 bit 1 copied to g_4158a0[side] by menu_saveLeaderDoneFlags (confirmed) */
    unsigned char pad51[0x54 - 0x51];
    int           i54, i58, i5c, i60; /* 0x054..0x060 lw, copied to the result globals g_9b4158/4160/4164/415c by scene_WinQuoteCalcSideBonus when playStyle != 0 (confirmed int) */
    int           w64[3];      /* 0x064 cleared by side_clearStats (confirmed int) */
    unsigned char pad70[0x78 - 0x70];
    int          *memberPtr[3];/* 0x078 one per member, returned by side_getMemberTask (confirmed) */
    unsigned char pad84[0x90 - 0x84];    /* 0x090..0x11C and 0x140..0x148 are ints cleared by side_clearStats */
    int           w90[6];      /* 0x090 cleared with wa8[] by scene_GamePlayFightSetup (confirmed int) */
    int           wa8[6];      /* 0x0A8 two ints per member, [member*2 + k] read by side_getMemberExtraTask / side_getExtraTaskByIndex (confirmed int; length likely) */
    int           wc0[16];     /* 0x0C0 int table indexed by Actor.slot5e4, cleared by bullet_deleteControlTask (confirmed int; length guess) */
    int           w100[16];    /* 0x100 int table indexed by Actor.slot5e4, cleared by bullet_deleteObjectTask (confirmed int; length guess, ends at objTbl) */
    int          *objTbl[3];   /* 0x140 one task pointer per member ((id & 0x30) >> 4), task[4] returned by aft_getWork (confirmed pointer) */
    SideMember    member[3];   /* 0x14C (confirmed stride 0x20) */
    SideVec       vec[6];      /* 0x1AC cleared by side_clearBonusCounters (confirmed) */
    unsigned char pad1d0[0x248 - 0x1d0];
} Side;

typedef char Side_size_check[sizeof(Side) == 0x248 ? 1 : -1];

extern Side g_sides[4];        /* 0x9BDB50 */

#endif
