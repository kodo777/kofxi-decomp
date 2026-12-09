/* Match settings block at 0x92F358 (bss, g_settings).
 *
 * Why the base is 0x92F358 and not 0x92F338: CodeWarrior gives every separately declared bss global its own
 * 8-byte-aligned slot (0x92F338, 0x92F340, 0x92F348, 0x92F350 are 8 apart; same pattern in the 0x9BDxxx scene
 * state and the 0x1DDE7D8 block). 0x92F358..0x92F365 are 14 consecutive single bytes, which only an aggregate
 * produces. FUN_001549b0 (0x1549B0) initialises exactly this range: 0x358 = g_gameOpts.o2, 0x359 = g_gameOpts.o1,
 * 0x35E/0x35F/0x360 = 0, 0x361 = 127, 0x362 = 0x363 = 3, flags = 0 then bits 0,1,2,3,5,4 set, 0x365 = 1.
 * 0x366..0x36F is never referenced (padding or unused members); the next object (0x92F370, 0x400 bytes) is separate.
 *
 * Every member access still compiles to its own lui/%lo(g_settings+off) pair at -sdatathreshold 0, exactly like the
 * old scalar globals (verified on every converted function, see docs/LOG.md).
 * Confidence of each member is given as confirmed / likely / guess. */
#ifndef SETTINGS_H
#define SETTINGS_H

/* Bits of the flag byte at 0x92F364 (g_settings.flags). The original used plain mask operations on an
 * unsigned char, not bitfields: CodeWarrior compiles a one-bit field test to `dsll32/dsrl32` extraction and a
 * store to `li -5; and; andi; sll; or`, while the original has `andi 0x8`, `ori 0x4`, `andi 0xfb`
 * (checked on scene_CntDemoB, see docs/MATCHING-TIPS.md). So the members stay masks. */
#define SETF_0 0x01   /* set at init; tested by hit/collision-side code at 0x158590, 0x1598xx (guess: an on/off option) */
#define SETF_1 0x02   /* set at init; tested at 0x159F8C */
#define SETF_2 0x04   /* set at init and by scene_ModeSetup, cleared there for GM_ENDLESS / 14; tested at 0x19E4xx-0x19EAxx (likely) */
#define SETF_3 0x08   /* set at init; scene_CntDemoB takes the continue-demo task path when set (confirmed use) */
#define SETF_4 0x10   /* set at init; tested at 0x14D7xx */
#define SETF_5 0x20   /* set at init */
#define SETF_6 0x40   /* tested by the scene 0x300 callback scene_ModeSetupLoop */

typedef struct Settings {
    unsigned char optB;        /* 0x00 (0x92F358) = g_gameOpts.o2 at init (confirmed copy; meaning unknown) */
    unsigned char optA;        /* 0x01 (0x92F359) = g_gameOpts.o1 at init (confirmed copy; meaning unknown) */
    unsigned char playStyle;   /* 0x02 (0x92F35A) per game mode: 0 arcade/practice, 1 single, 2 team, 3 endless (confirmed, scene_ModeSetup) */
    unsigned char arcadeMode;  /* 0x03 (0x92F35B) Arcade/Arrange rules for this match: 1 Arcade, 0 Arrange (confirmed in PCSX2). = g_gameOpts.arcadeMode when a mode starts; forced 1 or 0 by some modes (scene_ModeSetup). 1: PACK\FIGHTA.BCC and DATA\PLA/PLA2 (the Arcade move and CPU data), 8 instead of 16 object slots per side (bullet_findFreeSlot and the slot loops) */
    unsigned char opt3;        /* 0x04 (0x92F35C) = g_gameOpts.o3 when a mode starts, 0 in endless (confirmed copy) */
    unsigned char opt4;        /* 0x05 (0x92F35D) = g_gameOpts.o4, single-play modes only (confirmed copy) */
    unsigned char b06;         /* 0x06 (0x92F35E) 0 at init */
    unsigned char b07;         /* 0x07 (0x92F35F) 0 at init, read in 13 places */
    unsigned char b08;         /* 0x08 (0x92F360) 0 at init; scene8_init picks its callback on == 1 */
    unsigned char b09;         /* 0x09 (0x92F361) 127 at init */
    unsigned char b0a;         /* 0x0A (0x92F362) 3 at init */
    unsigned char b0b;         /* 0x0B (0x92F363) 3 at init */
    unsigned char flags;       /* 0x0C (0x92F364) SETF_* bits; 0 then bits 0-5 set at init (confirmed) */
    unsigned char b0d;         /* 0x0D (0x92F365) 1 at init */
} Settings;

extern Settings g_settings;    /* 0x92F358 */

#endif
