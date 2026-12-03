#include "symbols.h"
#include "scene.h"

extern void side_directorRequestNextPhase(int a, unsigned char *b, int c);
extern void actor_applyFlagRequests(unsigned char *a);
extern void side_checkPartnerCallRequest(int a);
extern void side_checkShiftRequest(int a);

/* side_directorBattleStart 0x184EF0, 352 bytes */
/* desc: Side director phase that clears flag 0x20 on the first member's actor and requests the next phase. */
void side_directorBattleStart(int a)
{
    unsigned char *t = *(unsigned char **)(a + 16);
    unsigned char id = *t;
    unsigned char *u = *(unsigned char **)((char *)g_sides[id].w64[0] + 16);
    *(unsigned short *)(u + 0x3a4) = *(unsigned short *)(u + 0x3a4) & ~0x20;
    side_directorRequestNextPhase(a, u, id);
}

/* func_00184F40 0x184F40 */
void func_00184F40(int a)
{
    unsigned char *t = *(unsigned char **)(a + 16);
    int i;
    g_sides[*t].pad10[0] = 0;
    side_collectMemberStateRequests(t);
    for (i = 0; i < g_sides[*t].b05; i++) {
        t[10 + i] = t[16 + i];
        t[16 + i] = 0xff;
    }
    actor_applyFlagRequests(t + 30);
    side_checkPartnerCallRequest(a);
    side_checkShiftRequest(a);
    side_applyMemberStateRequests(t);
    side_directorCheckNextPhase(a);
}
