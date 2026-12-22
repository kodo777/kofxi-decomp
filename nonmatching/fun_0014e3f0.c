/* NON-MATCHING best attempt: best 99.6% (was 99.5%), size exact (7844): the slot number shares the range-clamp variable lo (no separate n; from the 2026-12-22 permuter run on the worktree attempt; lo is dead after start += lo in every case, so behaviour is the same; if this is ever matched with the reuse, it goes on the permuter cleanup worklist: check whether a clean version with a separate n still matches). Before that (99.5%, was 97.2%): 44 words left, all one register-colouring cause in case 1/7 (target start s2, slot offset s2, @586=&slot.f4 s3, n s4; ours start s4, n s2, offset s3, @586 s4). What gave it: 'start = X; end = start;' BEFORE lo/hi and 'end += N' in every switch arm (webs are numbered by first definition; removes the extra andi and the lo/end swaps); switch (stageFlag) { case 1: default: }; bit = !(mask & (1 << k)); i = i + 2; cnt > 6; one 4-way || on f4144; one shared return -1; snd_checkSeSlotFree with u8 prototype. Tried, no change on the 44 words: 3 declaration orders of n/start/lo/hi/end/j, unused label and goto label before the case 1/7 fill. NEXT (untested, from replaying simplify by hand on the diag log): case 1/7's n is the first web of n so it keeps the low variable number (n50) and is visited before @586 (n85); if it were a later web (@8xx, numbered between 85 and 598) the order comes out as in the target. Give n an earlier definition/use in the function (e.g. reuse n for an earlier value, or n = 0 at the top if it survives), not a new declaration order. explain --keep + grep the COLOR/IGRAPH lines of build/explain/fun_0014e3f0/diag.log; colorsolve takes > 2 min on this function. */
/* called here with the full code / three arguments: hide the narrower funcs.h prototypes */
#define snd_checkSeSlotFree snd_checkSeSlotFree_proto
#define snd_playBgmFromMemory snd_playBgmFromMemory_proto
#include "symbols.h"
#include "slot.h"
#undef snd_checkSeSlotFree
#undef snd_playBgmFromMemory
extern unsigned char snd_checkSeSlotFree(unsigned char, unsigned char, unsigned char);
extern void snd_playBgmFromMemory();

/* One 8-byte sound table entry, indexed by the low byte of the code. */
typedef struct SeEntry {
    unsigned char idLo;
    unsigned char idHi;
    unsigned char type;   /* selects the play path (second switch) */
    unsigned char b3;     /* priority-like value given to the slot search, kept in Slot.f414a */
    unsigned char b4;     /* volume selector for FUN_0014aa00/FUN_0014aaf0 */
    unsigned char b5;     /* low 5 bits: slot offset (31 = any), high 3 bits: slot range kind */
    unsigned char b6;     /* bit 0 -> FUN_001b4a30 */
    signed char   b7;     /* value for FUN_001b9d68 */
} SeEntry;

typedef struct SeTablePair {
    SeEntry *a;
    SeEntry *b;
} SeTablePair;

extern int (*g_35e440[])(unsigned int, Actor **);
extern SeTablePair g_392240[];
extern SeEntry *g_3921a0[];
extern SeEntry g_398f00[];
extern SeEntry *g_415d38;
extern unsigned short g_3997e0[];
extern unsigned short g_3997d0[];
extern unsigned char g_415d18;
extern long long g_415d30;
extern int g_415d50[][2];
extern unsigned char g_415d80[];
extern unsigned char g_87eac0;
extern int g_87eac8;
extern int g_87ead0;
extern unsigned char g_87ead8;
extern int g_87eae0;
extern char g_47b2c0[][0x46000];
extern char s_3dcfd0[];
extern char s_3dd000[];
extern char s_3dd020[];
extern char s_3dd040[];
extern void FUN_0044f2c0(void);
extern void FUN_0081c2c0(void);
extern void FUN_00886cc0(void);

extern void FUN_001284a8(char *, ...);
extern int FUN_0014aa00(unsigned int, unsigned char);
extern int FUN_0014aaf0(unsigned char);
extern int FUN_0014ab80(int);
extern void slots_clearEntry(unsigned char);
extern unsigned char FUN_0014cf30(unsigned char, unsigned char, unsigned char);
extern SeEntry *snd_getGroup0SeTable(void);
extern SeEntry *snd_getGroup4SeTable(void);
extern void snd_playBgm(unsigned int);
extern Actor *side_getMemberActor(unsigned int);
extern short actor_getHealth(unsigned int);
extern float rand_gameUnitFloat(void);
extern void FUN_001b9280(int);
extern void FUN_001b4a30(int, int);
extern void FUN_001ba088(int, int);
extern void FUN_001b9d68(int, int, int);
extern void FUN_001bc260(int, void *, int);

/* FUN_0014e3f0 0x14E3F0, 7856 bytes */
/* desc: sound request dispatcher: decodes a code (table in bits 8-11, entry in the low byte, flags above), picks a slot and starts the sound */
int FUN_0014e3f0(unsigned int code, Actor *actor)
{
    Actor *obj;
    Actor *sub;
    unsigned char stageFlag;
    unsigned int t;
    unsigned short i;
    unsigned short sid;
    SeEntry *e;
    unsigned int idx;
    unsigned int mask;
    float f;
    unsigned char chr;
    unsigned short j;
    int k;
    int cnt;
    int bit;
    unsigned char lo;
    unsigned char hi;
    unsigned char end;
    unsigned char start;

    stageFlag = 0;
    sub = 0;
    t =(code >> 8) & 0xF;
    if (!(t == 4 || t == 1 || t == 2 || t == 3 || t == 5 || t == 6 || t == 7)) {
        return -1;
    }
    g_92ea20 = 0;
    g_35e060 = 0xFF;
    obj = actor;
    if (code == 0x412) {
        snd_playBgmFromMemory(code);
        return -1;
    }
    if (actor != 0) {
        if (actor->spriteAnimId > 384 && (code & 0xFFFF) == 0x208) {
            return -1;
        }
        if (actor->charId == 46 && code == 0x08000126 && (actor->spriteAnimId == 0x86 || actor->spriteAnimId == 0x89)) {
            code = 0x08000303;
        } else if (actor->charId > 40 && actor->charId < 48 && t == 1) {
            if (actor->spriteAnimId >= 384 || actor->spriteAnimId == 56) {
                if (actor->spriteAnimId == 56) {
                    code = (code & 0xFF) | 0x30000100;
                }
            } else {
                for (i = 0;; i = i + 2) {
                    if (g_3997e0[i] == 0xFFFF) {
                        break;
                    }
                    if ((code & 0xFF) == g_3997e0[i]) {
                        if (g_3997e0[i + 1] == 0x509) {
                            code = (code & 0xFFFF0000) | (g_3997e0[i + 1] | 0x100) | 0x70000000;
                        } else {
                            code = (code & 0xFFFF0000) | (g_3997e0[i + 1] | 0x100);
                        }
                        break;
                    }
                }
                if (actor->charId == 47) {
                    for (i = 0;; i = i + 2) {
                        if (g_3997d0[i] == 0xFFFF) {
                            break;
                        }
                        if ((code & 0xFF) == g_3997d0[i]) {
                            code = (code & 0xFFFF0000) | (g_3997d0[i + 1] | 0x100);
                            break;
                        }
                    }
                }
            }
        }
    }
    if (((code >> 8) & 0xF) == 5) {
        code = g_35e440[code & 0xFF](code, &obj);
        if (code == -1) {
            return -1;
        }
    }
    switch ((code >> 8) & 0xF) {
    case 0:
        e = snd_getGroup0SeTable();
        break;
    case 1:
        e = g_398f00;
        break;
    case 2:
        if (obj->id & 0x01E08000) {
            chr = side_getMemberActor(obj->id)->charId;
        } else {
            chr = obj->charId;
        }
        e = g_392240[chr].a;
        if ((code & 0xFF) == 0xFF) {
            code = (code & 0xFF0FFF00) | 0x2F;
            cnt = 0;
            for (k = 0; k < 13; k++) {
                if (g_slots[k].f0 == 0xAB) {
                    cnt++;
                }
            }
            FUN_001284a8(s_3dcfd0, cnt);
            if (cnt > 6) {
                g_415d18 = 0xCD;
                for (k = 8; k < 13; k++) {
                    if (k != 0 && k != 4) {
                        FUN_001b9280(g_slots[k].f4);
                        slots_clearEntry(k);
                    }
                }
            }
        } else if (actor_getHealth(obj->id) < 0 && (obj->flags494 & 1)) {
            return -1;
        }
        break;
    case 3:
        if (obj->id & 0x01E08000) {
            chr = side_getMemberActor(obj->id)->charId;
        } else {
            chr = obj->charId;
        }
        e = g_392240[chr].b;
        break;
    case 4:
        e = snd_getGroup4SeTable();
        snd_playBgm(code);
        return -1;
    case 6:
        e = g_3921a0[g_stageId];
        break;
    case 7:
        e = g_415d38;
        break;
    default:
        return -1;
    }
    if (e == 0) {
        return -1;
    }
    idx = code & 0xFF;
    e = &e[idx];
    sid = (e->idHi << 8) + e->idLo;
    if (((code >> 8) & 0xF) == 6) {
        stageFlag = snd_getStageSeFlag(sid);
        if (stageFlag) {
            sub = actor;
        }
    }
    if (sub != 0) {
        if ((code & 0x10000000) && sub->unk100[0x35] != 0) {
            return -1;
        }
    } else if (obj != 0) {
        if (code & 0x08000000) {
            *((unsigned char *)obj + 0x59C) |= 2;
            *(unsigned int *)((char *)obj + 0x5A4) = code & ~0x08000000;
            if (obj->bulletTask) {
                FUN_0015c870(0x1104, obj->bulletTask, 0, code & 0xFFFF);
            } else {
                FUN_0015c870(0x1104, side_getMemberTask(obj->id), 0, code & 0xFFFF);
            }
            return -1;
        }
        if (code & 0x01000000) {
            if (!(*((unsigned char *)obj + 0x59C) & 8)) {
                return -1;
            }
        }
        if (code & 0x02000000) {
            if (obj->bulletTask) {
                FUN_0015c870(0x1107, obj->bulletTask, 0, code & 0xFFFF);
            } else {
                FUN_0015c870(0x1107, side_getMemberTask(obj->id), 0, code & 0xFFFF);
            }
            return -1;
        }
        if ((code & 0x10000000) && obj->animLoopCount != 0) {
            return -1;
        }
    }
    mask = (code & 0x00F00000) >> 20;
    if (mask) {
        f = 0.0f;
        for (k = 0; k < 4; k++) {
            bit = !(mask & (1 << k));
            if (bit) {
                continue;
            }
            switch (k) {
            case 0:
                f = f + 2.0f * rand_gameUnitFloat();
                break;
            case 1:
                f = f + 4.0f * rand_gameUnitFloat();
                break;
            case 2:
                f = f + 8.0f * rand_gameUnitFloat();
                break;
            case 3:
                f = f + 16.0f * rand_gameUnitFloat();
                break;
            }
            break;
        }
        if ((short)f != 0) {
            return -1;
        }
    }

    switch (e->type) {
    case 0:
        if (g_gameMode == 8 && (idx == 110 || idx == 111)) {
            return -1;
        }
        if (idx == 104) {
            FUN_001284a8(s_3dd000, g_415d30++);
        }
        g_87ead0 = FUN_0014aaf0(e->b4);
        g_87eac8 = e->b7;
        g_87eac0 = e->b6 & 1;
        FUN_001b9280(g_87eae0);
        FUN_001ba088(g_87eae0, g_87ead0);
        FUN_001b4a30(g_87eae0, g_87eac0);
        FUN_001bc260(g_87eae0, FUN_00886cc0, sid);
        g_87ead8 = 0xAB;
        return -1;

    case 1:
    case 7:
        start = 8;
        end = start;
        lo = e->b5 & 0x1F;
        hi = (e->b5 >> 5) & 7;
        switch (hi) {
        case 0:
            end += 4;
            break;
        case 1:
            start += 5;
            end = start;
            break;
        case 2:
            end += 4;
            break;
        default:
            end += 4;
            break;
        }
        if (lo != 31) {
            if (end - start < lo) {
                lo = end - start;
            }
            start += lo;
            end = start;
        }
        if (hi == 1) {
            lo = snd_checkSeSlotFree(start, end + 1, e->b3);
        } else {
            lo = FUN_0014cf30(start, end + 1, e->b3);
        }
        if (lo == 0xFF) {
            return -1;
        }
        if (g_stageId == 7 && idx >= 5) {
            for (j = start; j < end + 1; j++) {
                if (*(unsigned short *)&g_slots[j].f4144 >= 0x605u) {
                    return -1;
                }
            }
        }
        if (g_stageId == 4 && idx == 12) {
            for (j = start; j < end + 1; j++) {
                if (*(unsigned char *)&g_slots[j].f4144 == 12) {
                    return -1;
                }
            }
        }
        g_slots[lo].f414c = FUN_0014aa00(code, e->b4);
        g_slots[lo].f4150 = e->b7;
        g_slots[lo].pad4154 = e->b6 & 1;
        FUN_001b9280(g_slots[lo].f4);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001ba088(g_slots[lo].f4, g_slots[lo].f414c);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001b9d68(g_slots[lo].f4, 0, g_slots[lo].f4150);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001bc260(g_slots[lo].f4, FUN_0044f2c0, sid);
        g_slots[lo].f4140 = (int)obj;
        if (obj != 0) {
            switch (stageFlag) {
            case 1:
                if (code & 0x20000000) {
                    g_slots[lo].f415c = (int)actor;
                }
                if (code & 0x40000000) {
                    g_slots[lo].f415c = (int)actor;
                }
                break;
            default:
                if (code & 0x20000000) {
                    g_slots[lo].f4148 = obj->animId;
                }
                if (code & 0x40000000) {
                    g_slots[lo].f4148 = obj->animId;
                }
                break;
            }
        }
        g_slots[lo].f0 = 0xAB;
        g_slots[lo].f4144 = code;
        g_slots[lo].f414a = e->b3;
        g_slots[lo].f4156 = stageFlag;
        g_slots[lo].f4158 = code;
        g_slots[lo].f4155 = 0;
        return (signed char)lo;

    case 11:
        start = (obj->id & 0xC) + 1;
        end = start;
        end += 2;
        for (j = start; j < end + 1; j++) {
            if (idx == *(unsigned char *)&g_slots[j].f4144) {
                return -1;
            }
        }
        lo = snd_findSeSlot(start, end + 1, e->b3);
        if (lo != 0xFF) {
            goto fill2;
        }
        goto range2;

    case 2:
        if (idx != 37 && idx != 38 && idx != 56 && idx != 62 && g_415d18 != 0) {
            FUN_001284a8(s_3dd020, code);
            return -1;
        }
    range2:
        start = 8;
        end = start;
        lo = e->b5 & 0x1F;
        hi = (e->b5 >> 5) & 7;
        switch (hi) {
        case 0:
            end += 4;
            break;
        case 1:
            end += 4;
            break;
        case 2:
            end += 4;
            break;
        default:
            end += 4;
            break;
        }
        if (lo != 31) {
            if (end - start < lo) {
                lo = end - start;
            }
            start += lo;
            end = start;
        }
        if (idx == 37 || idx == 38 || idx == 56 || idx == 62) {
            start = 0;
            end = 12;
        }
        if (idx == 37) {
            if (g_415d10 != 0) {
                return -1;
            }
            g_415d10 = 1;
        }
        lo = FUN_0014cf30(start, end + 1, e->b3);
        if (lo == 0xFF) {
            if (code == 271 || code == 272 || code == 274 || code == 275) {
                FUN_001284a8(s_3dd040);
            }
            return -1;
        }
        if (g_slots[lo].f4144 == 271 || g_slots[lo].f4144 == 272 || g_slots[lo].f4144 == 274 || g_slots[lo].f4144 == 275) {
            return -1;
        }
    fill2:
        g_slots[lo].f414c = FUN_0014aa00(code, e->b4);
        g_slots[lo].f4150 = e->b7;
        g_slots[lo].pad4154 = e->b6 & 1;
        FUN_001b9280(g_slots[lo].f4);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001ba088(g_slots[lo].f4, g_slots[lo].f414c);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001b9d68(g_slots[lo].f4, 0, g_slots[lo].f4150);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001bc260(g_slots[lo].f4, FUN_0081c2c0, sid);
        g_slots[lo].f4140 = (int)obj;
        if (obj != 0) {
            if (code & 0x20000000) {
                g_slots[lo].f4148 = obj->animId;
            }
            if (code & 0x40000000) {
                g_slots[lo].f4148 = obj->animId;
            }
        }
        g_slots[lo].f0 = 0xAB;
        g_slots[lo].f4144 = code;
        g_slots[lo].f414a = e->b3;
        g_slots[lo].f4156 = stageFlag;
        g_slots[lo].f4158 = code;
        g_slots[lo].f4155 = 0;
        return (signed char)lo;

    case 9:
        start = (obj->id & 0xC) + 1;
        end = start;
        lo = e->b5 & 0x1F;
        hi = (e->b5 >> 5) & 7;
        switch (hi) {
        case 0:
            end += 2;
            break;
        case 1:
            end += 2;
            break;
        case 2:
            end += 2;
            break;
        default:
            end += 2;
            break;
        }
        if (lo != 31) {
            if (end - start < lo) {
                lo = end - start;
            }
            start += lo;
            end = start;
        }
        lo = FUN_0014cf30(start, end + 1, e->b3);
        if (lo == 0xFF) {
            return -1;
        }
        for (k = 0; k < 6; k++) {
            if (g_415d80[k] == chr) {
                goto fill3;
            }
        }
        return -1;

    case 3:
        lo = obj->id & 0xC;
        for (k = 0; k < 6; k++) {
            if (g_415d80[k] == chr) {
                goto fill3;
            }
        }
        return -1;
    fill3:
        g_slots[lo].f414c = FUN_0014aaf0(e->b4);
        g_slots[lo].f4150 = e->b7;
        g_slots[lo].pad4154 = e->b6 & 1;
        FUN_001b9280(g_slots[lo].f4);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001ba088(g_slots[lo].f4, g_slots[lo].f414c);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001b9d68(g_slots[lo].f4, 0, g_slots[lo].f4150);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001bc260(g_slots[lo].f4, (void *)g_415d50[k][0], sid);
        g_slots[lo].f4140 = (int)obj;
        if (obj != 0) {
            if (code & 0x20000000) {
                g_slots[lo].f4148 = obj->animId;
            }
            if (code & 0x40000000) {
                g_slots[lo].f4148 = obj->animId;
            }
        }
        g_slots[lo].f0 = 0xAB;
        g_slots[lo].f4144 = code;
        g_slots[lo].f414a = e->b3;
        g_slots[lo].f4156 = stageFlag;
        g_slots[lo].f4158 = code;
        g_slots[lo].f4155 = 0;
        return (signed char)lo;

    case 10:
        start = (obj->id & 0xC) + 1;
        end = start;
        lo = e->b5 & 0x1F;
        hi = (e->b5 >> 5) & 7;
        switch (hi) {
        case 0:
            end += 2;
            break;
        case 1:
            end += 2;
            break;
        case 2:
            end += 2;
            break;
        default:
            end += 2;
            break;
        }
        if (lo != 31) {
            if (end - start < lo) {
                lo = end - start;
            }
            start += lo;
            end = start;
        }
        lo = FUN_0014cf30(start, end + 1, e->b3);
        if (lo == 0xFF) {
            return -1;
        }
        for (k = 0; k < 2; k++) {
            if ((&g_415d40)[k] == chr) {
                goto fill4;
            }
        }
        return -1;

    case 6:
        lo = obj->id & 0xC;
        for (k = 0; k < 2; k++) {
            if ((&g_415d40)[k] == chr) {
                goto fill4;
            }
        }
        return -1;
    fill4:
        g_slots[lo].f414c = FUN_0014aaf0(e->b4);
        g_slots[lo].f4150 = e->b7;
        g_slots[lo].pad4154 = e->b6 & 1;
        FUN_001b9280(g_slots[lo].f4);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001ba088(g_slots[lo].f4, g_slots[lo].f414c);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001b9d68(g_slots[lo].f4, 0, g_slots[lo].f4150);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001bc260(g_slots[lo].f4, g_47b2c0[k], sid);
        g_slots[lo].f4140 = (int)obj;
        if (obj != 0) {
            if (code & 0x20000000) {
                g_slots[lo].f4148 = obj->animId;
            }
            if (code & 0x40000000) {
                g_slots[lo].f4148 = obj->animId;
            }
        }
        g_slots[lo].f0 = 0xAB;
        g_slots[lo].f4144 = code;
        g_slots[lo].f414a = e->b3;
        g_slots[lo].f4156 = stageFlag;
        g_slots[lo].f4158 = code;
        g_slots[lo].f4155 = 0;
        return (signed char)lo;

    case 4:
        start = (obj->id & 0xC) + 1;
        end = start;
        lo = e->b5 & 0x1F;
        hi = (e->b5 >> 5) & 7;
        switch (hi) {
        case 0:
            end += 2;
            break;
        case 1:
            end += 2;
            break;
        case 2:
            end += 2;
            break;
        default:
            end += 2;
            break;
        }
        if (lo != 31) {
            if (end - start < lo) {
                lo = end - start;
            }
            start += lo;
            end = start;
        }
        lo = FUN_0014cf30(start, end + 1, e->b3);
        if (lo == 0xFF) {
            return -1;
        }
        for (k = 0; k < 6; k++) {
            if (g_415d80[k] == chr) {
                goto found4;
            }
        }
        return -1;
    found4:
        if (obj->charId == 28) {
            if (idx == 1) {
                g_slots[lo].f414c = FUN_0014ab80(250);
            } else {
                g_slots[lo].f414c = FUN_0014aa00(code, e->b4);
            }
        } else if (obj->charId == 23) {
            if (idx == 8 || idx == 9) {
                g_slots[lo].f414c = FUN_0014ab80(250);
            } else if (idx == 12) {
                g_slots[lo].f414c = FUN_0014ab80(220);
            } else {
                g_slots[lo].f414c = FUN_0014aa00(code, e->b4);
            }
        } else if (obj->charId == 18) {
            if (idx == 13 || idx == 14 || idx == 15) {
                g_slots[lo].f414c = FUN_0014ab80(250);
            } else {
                g_slots[lo].f414c = FUN_0014aa00(code, e->b4);
            }
        } else if (obj->charId == 24) {
            if (idx == 11 || idx == 7) {
                g_slots[lo].f414c = FUN_0014ab80(250);
            } else {
                g_slots[lo].f414c = FUN_0014aa00(code, e->b4);
            }
        } else {
            g_slots[lo].f414c = FUN_0014aa00(code, e->b4);
        }
        g_slots[lo].f4150 = e->b7;
        g_slots[lo].pad4154 = e->b6 & 1;
        FUN_001b9280(g_slots[lo].f4);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001ba088(g_slots[lo].f4, g_slots[lo].f414c);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001b9d68(g_slots[lo].f4, 0, g_slots[lo].f4150);
        FUN_001b4a30(g_slots[lo].f4, (unsigned char)g_slots[lo].pad4154);
        FUN_001bc260(g_slots[lo].f4, (void *)g_415d50[k][0], sid);
        g_slots[lo].f4140 = (int)obj;
        if (obj != 0) {
            if (code & 0x20000000) {
                g_slots[lo].f4148 = obj->animId;
            }
            if (code & 0x40000000) {
                g_slots[lo].f4148 = obj->animId;
            }
        }
        g_slots[lo].f0 = 0xAB;
        g_slots[lo].f4144 = code;
        g_slots[lo].f414a = e->b3;
        g_slots[lo].f4156 = stageFlag;
        g_slots[lo].f4158 = code;
        g_slots[lo].f4155 = 0;
        return (signed char)lo;

    case 8:
        start = 0;
        end = 0;
        lo = e->b5 & 0x1F;
        hi = (e->b5 >> 5) & 7;
        switch (hi) {
        case 0:
            end += 5;
            break;
        case 1:
            start += 5;
            end = start;
            break;
        case 2:
            start += 10;
            end += 5;
            break;
        default:
            end += 5;
            break;
        }
        if (lo != 31) {
            if (end - start < lo) {
                lo = end - start;
            }
            start += lo;
            end = start;
        }
        lo = FUN_0014cf30(start, end + 1, e->b3);
        if (lo == 0xFF) {
            return -1;
        }
        g_slots[lo].f414c = FUN_0014aa00(code, e->b4);
        FUN_001b9280(g_slots[lo].f4);
        FUN_001b4a30(g_slots[lo].f4, e->b6 & 1);
        FUN_001ba088(g_slots[lo].f4, g_slots[lo].f414c);
        FUN_001b4a30(g_slots[lo].f4, e->b6 & 1);
        FUN_001b9d68(g_slots[lo].f4, 0, e->b7);
        FUN_001b4a30(g_slots[lo].f4, e->b6 & 1);
        FUN_001bc260(g_slots[lo].f4, FUN_0044f2c0, sid);
        g_slots[lo].f4140 = (int)obj;
        if (obj != 0) {
            if (code & 0x20000000) {
                g_slots[lo].f4148 = obj->animId;
            }
            if (code & 0x40000000) {
                g_slots[lo].f4148 = obj->animId;
            }
        }
        g_slots[lo].f0 = 0xAB;
        g_slots[lo].f4144 = code;
        g_slots[lo].f414a = e->b3;
        g_slots[lo].f4156 = stageFlag;
        g_slots[lo].f4158 = code;
        g_slots[lo].f4155 = 0;
        return (signed char)lo;
    }
    return -1;
}
