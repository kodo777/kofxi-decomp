#include "symbols.h"
extern void pad_resetSlot(int a, int b);
extern int pad_getSlotBufferedInput(int a, int b, int c);
#include "scene.h"
#include "challenge.h"
extern int actor_pollCmdSlots(char *a);
extern unsigned short *actor_getCharCmdList(unsigned short a, int b);
extern void actor_loadCharCmdEntry(unsigned short a, int b, void *c);
extern int actor_checkCmdAll(char *a, void *b);
extern void actor_storeCmdSlot(char *a, void *b, int c);
extern void actor_clearSlot3B0(char *a, int i);
extern unsigned short actor_getCmdMoveOverrideStub(char *a);

/* actor_tryCommandMoves 0x165AF0, 1152 bytes */
/* desc: Scans the actor's command list against its input and, when one succeeds, starts it and returns its move value, otherwise
 * -1. */
int actor_tryCommandMoves(char *a, int b)
{
    unsigned char sp[0x30];
    int s3 = -1;
    int s7;
    int i;
    int n;
    int r;
    int s0;
    unsigned short *p;
    unsigned short v;
    char *q;

    s7 = actor_getPadSlot(*(int *)(a + 0xDC));
    if ((unsigned char)b < 2 && !(*(unsigned char *)(a + 0x281) & 0x30)) {
        i = 0;
        q = a;
        do {
            if (*(unsigned char *)(q + 0x3C2) >= 2) actor_clearSlot3B0(a, i);
            i++;
            q += 0x1C;
        } while (i < 2);
    }
    r = actor_pollCmdSlots(a);
    if ((r & 0xC) == 8) actor_takeCmdSlot1Move(a);
    if ((r & 3) == 2) {
        s3 = 0;
    } else {
        n = pad_getSlotBufferedInput(s7, 5, 0) & 0xFFFF;
        for (i = 0; i < n; i++) {
            s3 = -1;
            p = actor_getCharCmdList(*(unsigned short *)(a + 0xEA), b);
            for (;;) {
                v = *p;
                if (v == 0xFFFF) break;
                if (v & (0x80 >> *(unsigned char *)(a + 0xF7))) { p++; continue; }
                actor_loadCharCmdEntry(*(unsigned short *)(a + 0xEA), v >> 8, sp);
                sp[0x28] = i;
                sp[0x2A] = b;
                r = actor_checkCmdAll(a, sp);
                if (g_gameMode == 7 && r && g_challenge.b00 == 0
                    && ((*(unsigned int *)(a + 0xDC) & 0xC) >> 2) == g_9e9720) {
                    Side *sd = &g_sides[g_9e9720];
                    if (sd->member[sd->b03].m01 == 0x1D && *(unsigned short *)(sp + 4) == 0xE)
                        r = 0;
                }
                if (!r) { p++; continue; }
                actor_storeCmdSlot(a, sp, b);
                s0 = actor_pollCmdSlots(a);
                switch (s0 & 0xC) {
                case 4:
                    p++;
                    continue;
                case 8:
                    if (*(short *)(a + 0x502) == 0) actor_takeCmdSlot1Move(a);
                default:
                    switch (s0 & 3) {
                    case 1: s3 = -2; break;
                    case 2: s3 = 0; break;
                    }
                }
                if (s3 == -1) { p++; continue; }
                break;
            }
            if (s3 != -1) break;
        }
    }
    if (s3 == 0) {
    if (*(unsigned char *)(a + 0x3C2) != (unsigned char)b) return -1;
    {
        unsigned short f = actor_getCmdMoveOverrideStub(a);
        if (f == 0) f = *(unsigned short *)(a + 0x3BA);
        actor_applyCmdStartEffects(a);
        actor_payCmdGaugeCost(a);
        *(unsigned char *)(a + 0x3E8) = *(unsigned char *)(a + 0x3C4);
        if (*(unsigned int *)(a + 0x3B4) & 1) pad_resetSlot(s7, 2);
        pad_resetSlot(s7, 4);
        actor_clearSlot3B0(a, 0);
        actor_clearSlot3B0(a, 1);
        if (g_gameMode == 7) {
            if ((g_challenge.flags & 0x80000000) && *(unsigned char *)(a + 0x3C8) == 0x97)
                g_challenge.w0c |= 0x80000000;
        }
        return f;
    }
    }
    if (actor_isInHitStop(a) == 0) {
        char *q2;
        int j;
        j = 0;
        q2 = a;
        for (; j < 2; j++, q2 += 0x1C) {
            if (*(unsigned char *)(q2 + 0x3C2) < 2) {
                if (*(unsigned char *)(q2 + 0x3C3) != 0) (*(unsigned char *)(q2 + 0x3C3))--;
                if (*(unsigned char *)(q2 + 0x3C3) == 0) actor_clearSlot3B0(a, j);
                if (*(unsigned short *)(q2 + 0x3B8) != *(unsigned short *)(a + 0xEC)) actor_clearSlot3B0(a, j);
            }
        }
    }
    return s3;
}
