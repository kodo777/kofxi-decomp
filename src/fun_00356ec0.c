#include "symbols.h"
#include "challenge.h"

extern int side_judgeMatchWinner(void);
extern int side_getPointActorByIndex(int i);
extern void array_setS16(short *arr, int idx, short val);

/* FUN_00356ec0 0x356EC0, 360 bytes. Matched with one result variable p and a single `end: return p;`:
 * every return is `p = K; goto end;`, the fall-out is `p = 0;`, and p == 0 is `if (p == 0) goto end;`.
 * With separate `return K` statements the end label is an empty block of its own (nop in the beqz slot, 98.7%);
 * routing every exit through it lets it merge with the epilogue, so the beqzl copies ld ra as in the target. */
int FUN_00356ec0(void)
{
    int p;
    unsigned char s = g_challenge.step;
    switch (s) {
    case 0:
        g_challenge.w18 = 6;
        g_challenge.flags |= 0x80;
        g_challenge.flags |= 0x20000;
        g_challenge.flags |= 0x02000000;
        g_challenge.step = s + 1;
        break;
    case 1: {
        g_sides[g_9e9720].i38 = 560;
        g_sides[g_9e9720].i3c = 224;
        g_sides[g_9e9720 ^ 1].i38 = 560;
        g_sides[g_9e9720 ^ 1].i3c = 224;
        p = side_getPointActorByIndex(g_9e9720);
        if (p == 0) {
            goto end;
        }
        *(unsigned int *)((char *)p + 0x49c) |= 0x80;
        array_setS16((short *)((char *)p + 652), 0, 40);
        if (g_1d4d918 & 0x80) {
            if (g_9e9720 == side_judgeMatchWinner()) {
                (*(short *)&g_challenge.h32) = 0x2000;
                p = 1;
                goto end;
            }
            p = 2;
            goto end;
        }
        if (g_1d4d918 & 0x40000) {
            p = 2;
            goto end;
        }
        break;
    }
    }
    p = 0;
end:
    return p;
}
