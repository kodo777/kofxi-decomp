#include "symbols.h"
#include "scene.h"
#include "actor.h"

extern void actor_startPartnerAnim(char *p);
extern char *side_getMemberExtraWork(int a, int b);
extern void FUN_0014e3f0(int, int);

/* actor_runMemberKoState 0x17FC20, 432 bytes */
/* desc: Member state handler after a KO that starts the queued animation and, when the team has members left, the 60-frame blink
 * countdown. */
void actor_runMemberKoState(char *a0)
{
    int s1;
    char *s0;
    short r;
    unsigned char b;

    s0 = (char *)((int *)side_getMemberTask(*(unsigned int *)(*(char **)(a0 + 0x10) + 0xdc)))[4];
    if (*(unsigned short *)(s0 + 0xf2) == 0xffff) {
        return;
    }
    *(unsigned short *)(s0 + 0xf0) = *(unsigned short *)(s0 + 0xf2);
    actor_startPartnerAnim(s0);
    *(unsigned short *)(s0 + 0xf2) = 0xffff;
    if (g_settings.playStyle == 0) {
        r = side_sumMemberHealth((*(unsigned int *)(s0 + 0xdc) & 0xc) >> 2);
        b = *((unsigned char *)&g_sides[0].b05 + ((*(unsigned int *)(s0 + 0xdc) & 0xc) >> 2) * 0x248);
        if (b + r != 0) {
            if (!(*(int *)(s0 + 0x538) & 0x4000)) {
                FUN_0014e3f0(3, 0);
                *(unsigned int *)((char *)&g_sides[0].flags0c + ((*(unsigned int *)(s0 + 0xdc) & 0xc) >> 2) * 0x248) |= 2;
                *(char *)(s0 + 0x57c) = 60;
                for (s1 = 0; s1 < 2; s1++) {
                    char *p = side_getMemberExtraWork(*(int *)(s0 + 0xdc), s1 & 0xff);
                    if (p != 0) {
                        *(char *)(p + 0x57c) = 60;
                    }
                }
                *(int *)(s0 + 0x538) |= 0x4000;
            }
        } else if (!(g_1d4d918 & 0x20000)) {
            g_1d4d918 |= 0x20000;
        }
    } else if (!(g_1d4d918 & 0x20000)) {
        g_1d4d918 |= 0x20000;
    }
}
