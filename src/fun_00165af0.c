#include "symbols.h"
extern void FUN_00171810(int a, int b);
extern int FUN_00171ff0(int a, int b, int c);
#include "scene.h"
#include "challenge.h"
extern int FUN_001664f0(char *a);
extern unsigned short *FUN_00166240(unsigned short a, int b);
extern void FUN_00165f70(unsigned short a, int b, void *c);
extern int FUN_00166bc0(char *a, void *b);
extern void FUN_001680b0(char *a, void *b, int c);
extern void actor_clearSlot3B0(char *a, int i);
extern unsigned short FUN_00165930(char *a);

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
    r = FUN_001664f0(a);
    if ((r & 0xC) == 8) FUN_001662c0(a);
    if ((r & 3) == 2) {
        s3 = 0;
    } else {
        n = FUN_00171ff0(s7, 5, 0) & 0xFFFF;
        for (i = 0; i < n; i++) {
            s3 = -1;
            p = FUN_00166240(*(unsigned short *)(a + 0xEA), b);
            for (;;) {
                v = *p;
                if (v == 0xFFFF) break;
                if (v & (0x80 >> *(unsigned char *)(a + 0xF7))) { p++; continue; }
                FUN_00165f70(*(unsigned short *)(a + 0xEA), v >> 8, sp);
                sp[0x28] = i;
                sp[0x2A] = b;
                r = FUN_00166bc0(a, sp);
                if (g_gameMode == 7 && r && g_challenge.b00 == 0
                    && ((*(unsigned int *)(a + 0xDC) & 0xC) >> 2) == g_9e9720) {
                    Side *sd = &g_sides[g_9e9720];
                    if (sd->member[sd->b03].m01 == 0x1D && *(unsigned short *)(sp + 4) == 0xE)
                        r = 0;
                }
                if (!r) { p++; continue; }
                FUN_001680b0(a, sp, b);
                s0 = FUN_001664f0(a);
                switch (s0 & 0xC) {
                case 4:
                    p++;
                    continue;
                case 8:
                    if (*(short *)(a + 0x502) == 0) FUN_001662c0(a);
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
        unsigned short f = FUN_00165930(a);
        if (f == 0) f = *(unsigned short *)(a + 0x3BA);
        FUN_00167f60(a);
        FUN_001662d0(a);
        *(unsigned char *)(a + 0x3E8) = *(unsigned char *)(a + 0x3C4);
        if (*(unsigned int *)(a + 0x3B4) & 1) FUN_00171810(s7, 2);
        FUN_00171810(s7, 4);
        actor_clearSlot3B0(a, 0);
        actor_clearSlot3B0(a, 1);
        if (g_gameMode == 7) {
            if ((g_challenge.flags & 0x80000000) && *(unsigned char *)(a + 0x3C8) == 0x97)
                g_challenge.w0c |= 0x80000000;
        }
        return f;
    }
    }
    if (FUN_00166ba0(a) == 0) {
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
