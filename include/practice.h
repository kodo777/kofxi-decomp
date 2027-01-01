/* Practice-mode options, 11 bytes at 0x9CB240 (g_gameMode == GM_PRACTICE), and a saved copy at 0x9E8AE0.
 * practice_resetOpts clears all 11 (memset ..., 11) and sets oA = 2; practice_optsChanged compares the 11 bytes one by one with
 * g_practiceSaved (returns 1 when any differs: "options changed"); practice_clampOpts clamps o2/o4 depending on o0/o1.
 * Byte layout confirmed (memset size, lbu offsets); member meanings are guesses from the readers:
 *   o4 == 3: the side not controlled by g_9e9748 gets member[b03].guardGauge = -1 (practice_applyGuardOption/practice_resetMemberSubValues), o4 == 2: g_1dde8d8 = 60
 *   o6: 1 -> skill gauges (Side.i3c) = 224, 2/3 -> power gauges = 560 and skill = 224 (practice_applyGaugeMode)
 *   o0 == 0 && o1 != 11: dummy-action condition used with o4 == 3 (actor_regenGuardGauge) */
#ifndef PRACTICE_H
#define PRACTICE_H
typedef struct PracticeOpts {
    unsigned char o0;   /* 0x0 */
    unsigned char o1;   /* 0x1 compared with 11 (0xB) */
    unsigned char o2;   /* 0x2 clamped/reset by practice_clampOpts; == 7 tested by practice_applySideControl */
    unsigned char o3;   /* 0x3 */
    unsigned char o4;   /* 0x4 cases 2, 3 (see above) */
    unsigned char o5;   /* 0x5 == 0 tested in actor_refillPracticeHealth */
    unsigned char o6;   /* 0x6 gauge mode (guess) */
    unsigned char o7;   /* 0x7 */
    unsigned char o8;   /* 0x8 */
    unsigned char o9;   /* 0x9 stage choice: 17 = random (practice_pickRandomStage picks 0..16 != g_stageId), else g_3d2db0[o9] is loaded when it differs from g_1dde871 (practice_changeStage) (guess) */
    unsigned char oA;   /* 0xA = 2 after reset */
} PracticeOpts;

typedef char PracticeOpts_size_check[sizeof(PracticeOpts) == 11 ? 1 : -1];

extern PracticeOpts g_practice;       /* 0x9CB240 (guess) */

/* 0x9CB270: another 11-byte option record (third struct pass). gameOpts_reset resets it (memset 11, then 1,3,2,1,1,3,3,0,0,0,0 for
 * o0..oA); scene_ModeSetup / scene_AttractLeaderSel copy arcadeMode/o3/o4 into g_settings.arcadeMode/opt3/opt4 when a mode starts, FUN_001549b0
 * copies o2/o1 into g_settings.optB/optA, practice_applySideControl copies o1 to g_415c58. The saved copy of the option area at 0x9E8AE0 has a
 * symbol at +0x30 (g_9e8b10) as well, so the area 0x9CB240..0x9CB288 mirrors 0x9E8AE0... (likely a config/save image).
 * Byte layout confirmed (memset size, sb offsets); meaning: the game's option menu (guess). Members are offset-named. */
typedef struct GameOpts {
    unsigned char arcadeMode;   /* 0x0 Arcade/Arrange option: 1 Arcade (default after reset), 0 Arrange (confirmed in PCSX2); -> g_settings.arcadeMode */
    unsigned char o1;   /* 0x1 = 3; -> g_settings.optA, g_415c58 */
    unsigned char o2;   /* 0x2 = 2; -> g_settings.optB */
    unsigned char o3;   /* 0x3 = 1; -> g_settings.opt3 */
    unsigned char o4;   /* 0x4 = 1; -> g_settings.opt4 */
    unsigned char o5;   /* 0x5 = 3 */
    unsigned char o6;   /* 0x6 = 3 */
    unsigned char o7, o8, o9, oA; /* 0x7..0xA = 0 */
} GameOpts;

typedef char GameOpts_size_check[sizeof(GameOpts) == 11 ? 1 : -1];

extern GameOpts g_gameOpts;           /* 0x9CB270 (guess) */
extern PracticeOpts g_practiceSaved;  /* 0x9E8AE0 (guess) */

/* practice input recordings. A side's live list (InputList) is recorded from the pad or edited in the practice menu's input
   palette, saved per character into g_9cb290 (InputSeq), and played back through the side's InputPlay, which points at either */
typedef struct InputSeq {      /* one saved recording, 0x4B2 bytes */
    unsigned short len;         /* 0x0 entries used */
    unsigned short data[600];   /* 0x2 one pad word per frame */
} InputSeq;
typedef struct InputList {     /* a side's live list, 0x4B4 bytes */
    unsigned char state;        /* 0x0 1 = waiting for the first input, 2 = recording */
    unsigned char chara;        /* 0x1 the character it belongs to */
    unsigned short len;         /* 0x2 entries used (the write position while recording) */
    unsigned short data[600];   /* 0x4 */
} InputList;
typedef struct InputPlay {     /* a side's playback state, 12 bytes */
    unsigned char state;        /* 0x0 3 = playing */
    unsigned short pos;         /* 0x2 the entry played next */
    InputSeq *rec;              /* 0x4 a saved recording played back */
    InputList *live;            /* 0x8 the live list played back */
} InputPlay;
typedef char InputSeq_size_check[sizeof(InputSeq) == 0x4B2 ? 1 : -1];
typedef char InputList_size_check[sizeof(InputList) == 0x4B4 ? 1 : -1];
typedef char InputPlay_size_check[sizeof(InputPlay) == 12 ? 1 : -1];

extern InputSeq g_9cb290[2][49];      /* saved recordings per side and character */
extern InputPlay g_9e8af0[2];         /* playback state per side */
extern InputList g_9e8b10[2];         /* live input list per side */
#endif
