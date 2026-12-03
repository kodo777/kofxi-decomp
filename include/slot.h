/* Slot g_slots[14] at 0x415DC0, stride 0x4180 (pass 4, 2026-11-08; was 7 private views in the 0x14CA70..0x14D1F0 files).
 * Each slot is a loaded resource/sound-like record: f0 is its in-use byte, f4 a handle released through FUN_001b9280.
 * Confidence words as in include/scene.h: confirmed = type and offset seen in matched code and asm, likely = from usage,
 * guess = meaning inferred from call context. Unknown ranges are padding. */
#ifndef SLOT_H
#define SLOT_H

typedef struct Slot {
    unsigned char f0;          /* 0x0000 in use: cleared by slots_releaseIndex/slots_clearEntry, == 0 picked by snd_checkSeSlotFree (confirmed u8, meaning likely) */
    char          pad0001[3];
    int           f4;          /* 0x0004 handle passed to FUN_001b9280 on release (slots_releaseIndex, slots_releaseFirstSix, slots_releaseAll) (confirmed int) */
    char          pad0008[0x4140 - 0x8];
    int           f4140;       /* 0x4140 cleared by slots_clearEntry (confirmed int) */
    unsigned int  f4144;       /* 0x4144 low 12 bits = id, 0x125/0x126/0x13E are kept by slots_releaseAll (confirmed u32, meaning likely) */
    short         f4148;       /* 0x4148 cleared by slots_clearEntry (confirmed short) */
    unsigned char f414a;       /* 0x414A compared by snd_findSeSlot (confirmed u8) */
    char          pad414b;
    int           f414c;       /* 0x414C base value added to a scaled float, passed to FUN_001ba088 (likely int) */
    int           f4150;      /* 0x4150 last value given to FUN_001b9d68 by the parked FUN_0014d700 (volume-like, -15..15; likely int, meaning guess) */
    char          pad4154;
    unsigned char f4155;       /* 0x4155 cleared by slots_clearEntry, best-of search in the parked FUN_0014cf30 (confirmed u8) */
    unsigned char f4156;       /* 0x4156 compared with 1 by FUN_0014c760 (confirmed u8) */
    char          pad4157;
    int           f4158;       /* 0x4158 cleared by slots_clearEntry (confirmed int) */
    int           f415c;       /* 0x415C passed to snd_calcStagePan by FUN_0014c760 (confirmed int) */
    char          pad4160[0x4180 - 0x4160];
} Slot;

typedef char Slot_size_check[sizeof(Slot) == 0x4180 ? 1 : -1];

extern Slot g_slots[14];       /* 0x415DC0 */

#endif
