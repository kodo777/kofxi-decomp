#include "symbols.h"
#include "scene.h"

extern void side_directorRequestNextPhase(int a, unsigned char *b, int c);
extern void actor_applyFlagRequests(unsigned char *a);
extern void FUN_001852a0(int a);
extern void FUN_00185720(int a);

/* FUN_00184ef0 0x184EF0, 352 bytes */
void FUN_00184ef0(int a)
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
    FUN_001852a0(a);
    FUN_00185720(a);
    side_applyMemberStateRequests(t);
    FUN_00185050(a);
}
