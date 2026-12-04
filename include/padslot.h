/* Pad input slots at 0x9B48C0: 8 records of 0x22E bytes, up to g_charTbl (0x9B5A30) (struct pass T4, docs/PASS-PLAN.md).
 * Was RbBuf (pad_appendInputScript) plus 13 private SlotXXXX views. Names from the pad_* users (0x16A050-0x173800). */
#ifndef PADSLOT_H
#define PADSLOT_H
typedef struct PadHist {
    unsigned short frames;         /* +0 frames this input lasted: ++ while < 0x8000 (FUN_00172a10), script duration + 1 (likely) */
    unsigned short input;          /* +2 buttons | direction bits; the low byte is the direction (pad_getLastSlotDirection) (likely) */
} PadHist;

typedef struct PadSlot {
    unsigned short flags;          /* 0x000 set/cleared by pad_setSlotFlags/pad_clearSlotFlags; input kind 4 (confirmed) */
    unsigned short prev;           /* 0x002 input kind 0: previous frame (likely) */
    unsigned short cur;            /* 0x004 input kind 1: current buttons; pad_clearUnflaggedHoldTimes tests 0x100..0x2000 (likely) */
    unsigned short press;          /* 0x006 input kind 2: newly pressed (likely) */
    unsigned short rel;            /* 0x008 input kind 3: released (likely) */
    unsigned short held;           /* 0x00A input kind 7: = cur when repeatTimer is 0 (FUN_00172a10) (guess) */
    unsigned short kind8;          /* 0x00C input kind 8; not cleared by side_clearStatSlot (guess) */
    unsigned short holdTime[6];    /* 0x00E frames held per button 0x100..0x2000 (pad_checkSlotHoldTimes) (confirmed) */
    unsigned short head;           /* 0x01A write index into hist, mod 64 (confirmed) */
    PadHist hist[64];              /* 0x01C input history ring (confirmed) */
    unsigned short head2;          /* 0x11C write index into hist2, mod 64 (confirmed) */
    PadHist hist2[64];             /* 0x11E second history ring, written with hist (confirmed) */
    unsigned short count;          /* 0x21E ++, clamped to 7 (FUN_00172a10) (guess) */
    unsigned short repeatPeriod;   /* 0x220 set to 16 / 8 (guess) */
    unsigned short repeatTimer;    /* 0x222 ++ until >= repeatPeriod, then 0 (guess) */
    unsigned short turbo[4];       /* 0x224 random 0x100 << (0..3) per button (FUN_00172a10) (guess) */
    unsigned short lock;           /* 0x22C nonzero: pad_updateSlotUnlessLocked skips the controller update (likely) */
} PadSlot;

typedef char PadSlot_size_check[sizeof(PadSlot) == 0x22E ? 1 : -1];

extern PadSlot g_padSlots[8];        /* 0x9B48C0 */
#endif
