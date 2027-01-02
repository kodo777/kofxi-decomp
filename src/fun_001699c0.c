#include "symbols.h"
#include "actor.h"
#include "challenge.h"

extern int actor_checkCommandList(Actor *a, char *s, int n, int z);
extern void actor_clearGuardCancelRequests(Actor *a);
extern void actor_setColorEffect(Actor *a, int b, int c);
extern char s_362a30[];
extern char s_362970[];
extern char s_3628c0[];

/* actor_tryGuardCancelCommands 0x1699C0, 784 bytes */
/* desc: Checks the guard cancel command lists and pending request bits, returns the chosen move id and applies the color effect. */
unsigned short actor_tryGuardCancelCommands(Actor *a)
{
    unsigned short s0 = 0xffff;

    if (a->flags494 & 0x200) {
        if (a->flags494 & 0x400) {
            if (a->guardCancelTimer1 >= 0) {
                s0 = actor_checkCommandList(a, s_362a30, 8, 0);
            } else if (a->guardCancelTimer2 >= 0) {
                s0 = actor_checkCommandList(a, s_362970, 8, 0);
            } else if (a->guardCancelTimer3 >= 0) {
                s0 = actor_checkCommandList(a, s_3628c0, 7, 0);
            }
            if (!(a->flags494 & 0x8000000)) {
                unsigned int w = a->guardCancelFlags;
                if (w & 1) {
                    a->hitCheckTimer = 0;
                    a->catchCheckTimer = 0;
                    actor_clearGuardCancelRequests(a);
                    s0 = 0x3d;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 8;
                    }
                } else if (w & 2) {
                    a->hitCheckTimer = 0;
                    a->catchCheckTimer = 0;
                    actor_clearGuardCancelRequests(a);
                    s0 = 0x3e;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 8;
                    }
                } else if (w & 4) {
                    a->hitCheckTimer = 0;
                    a->catchCheckTimer = 0;
                    actor_clearGuardCancelRequests(a);
                    s0 = 0xa7;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 4;
                    }
                } else if (w & 8) {
                    a->hitCheckTimer = 0;
                    a->catchCheckTimer = 0;
                    a->shiftMemberIndex = side_getShiftMember((a->id & 0xc) >> 2, 0);
                    actor_clearGuardCancelRequests(a);
                    s0 = 0x46;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 2;
                    }
                } else if (w & 0x10) {
                    a->hitCheckTimer = 0;
                    a->catchCheckTimer = 0;
                    a->shiftMemberIndex = side_getShiftMember((a->id & 0xc) >> 2, 1);
                    actor_clearGuardCancelRequests(a);
                    s0 = 0x46;
                    if (g_gameMode == 7 && ((a->id & 0xc) >> 2) == g_9e9720) {
                        g_challenge.w0c |= 2;
                    }
                }
            }
        }
    }
    if (s0 != 0xffff) {
        a->hitCheckTimer = 0;
        a->catchCheckTimer = 8;
        actor_setColorEffect(a, 1, 8);
    }
    return s0;
}
