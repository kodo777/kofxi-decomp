#include "symbols.h"
#include "port.h"
#include "challenge.h"


typedef struct Obj49C {
    char pad[0x28C];
    short arr[0x108];
    unsigned int f49c;
} Obj49C;

extern Obj49C *side_getPointActorByIndex(int a, int b, int c, int d);
extern void array_setS16(short *arr, int idx, short val);

/* challenge_judgeWinActorFlag80 0x356E10, 176 bytes */
/* desc: Challenge step handler that sets challenge flags and the player actor's f49c bit 0x80, then runs the plain win check. */
Obj49C *challenge_judgeWinActorFlag80(void)
{
    Obj49C *p;
    int t;
    int a = 0x2000000;
    int b = 0x20000;
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        (*(unsigned char *)&g_challenge.step) = (*(unsigned char *)&g_challenge.step) + 1;
        break;
    case 1:
        (*(int *)&g_challenge.w18) = 5;
        t = (*(int *)&g_challenge.flags) | 0x80;
        (*(int *)&g_challenge.flags) = t | b;
        (*(int *)&g_challenge.flags) |= a;
        p = side_getPointActorByIndex(g_9e9720, a, b, t);
        if (p == 0) {
            return 0;
        }
        p->f49c |= 0x80;
        array_setS16(p->arr, 0, 0x28);
    default:
        break;
    }
    /* port: falls off with v0 from challenge_checkMatchResult, which the judge dispatcher reads as a byte (as in 0x3579C0) */
    PORT_ONLY(return (Obj49C *)) challenge_checkMatchResult();
}
