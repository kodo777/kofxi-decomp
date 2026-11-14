/* NON-MATCHING best attempt: best 98.1%: only real diff is the dead 'li a1,7' left in the case 0 body (target has it only in the beqzl delay slot). Fixed sh address: must be g_sides+0x15a folded in lui/addiu via a struct member, not 0x15a(v0); a separate g_9bdcaa symbol reorders the sh (86.2%). Tried without effect on the li: switch on the global directly, local v=7 before the switch, static inline helper with param. Untried: explicit default, do/while(0) around the body, permuter. */
#include "symbols.h"
#include "challenge.h"

extern unsigned char *FUN_0018a040();
extern void obj_dispatchFlagHandlers();
extern void FUN_00354160();

typedef struct {
    char pad[0x15a];
    short s15a;
} SideX;

static inline void setBoth(unsigned char v)
{
    g_challenge.b45 = v;
    g_challenge.b46 = v;
}

/* FUN_003579c0 0x3579C0, 288 bytes */
void FUN_003579c0(void)
{
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        setBoth(7);
        (*(int *)&g_challenge.w1c) = 2;
        (*(unsigned char *)&g_challenge.step) = (*(unsigned char *)&g_challenge.step) + 1;
        break;
    case 1:
        if (g_sceneId == 0x303) {
            unsigned char *o = FUN_0018a040(g_9e9720 ^ 1);
            if (o[0xf7] == 0) {
                obj_dispatchFlagHandlers(o, 0x5000000);
            }
            *(int *)((char *)&g_sides[0].i38 + (g_9e9720 ^ 1) * 0x248) = 0x230;
            *(int *)((char *)&g_sides[0].i3c + (g_9e9720 ^ 1) * 0x248) = 0xE0;
            *(short *)((char *)&((SideX *)g_sides)->s15a + g_9e9720 * 0x248) = -1;
        } else {
            return;
        }
        break;
    }
    FUN_00354160();
}
