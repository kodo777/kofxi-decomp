/* NON-MATCHING best attempt: best 85.0% (saved if/else); retry 80.5%: switch on step with case 0 break, case 1, default return 0 gives the target block order (beq 1, beqz, b ret0) and the case 0 tail (reload step, sb in delay of b to shared move v0,zero). Remaining: flags | 0x800000 | 0x80000000 must NOT fold (target ors 0x80 and 0x8000 separately and stores w18 after loading flags); two |= statements unfold but schedule w18 first; int cast of flags still folds. Case 1 0x40000 test still gives beqzl plus an extra break b/nop (tried if-return-2 and if-not-break-return-2). Next: switch plus a temp for flags or another unfolded OR form */
#include "symbols.h"
#include "challenge.h"
#include "scene.h"

extern int FUN_003114d0(void);

/* FUN_00356460 0x356460, 400 bytes */
int FUN_00356460(void)
{
    int i;
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        (*(int *)&g_challenge.w18) = 13;
        (*(int *)&g_challenge.flags) = (*(int *)&g_challenge.flags) | 0x800000 | 0x80000000;
        g_challenge.h3a = 5;
        g_challenge.b44 = 15;
        ((short *)&g_challenge.perSide[0])[g_9e9720 ^ 1] = 37;
        ((short *)&g_challenge.perSide[0])[g_9e9720] = 56;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        i = g_9e9720;
        g_sides[i].i38 = 560;
        g_sides[i].i3c = 224;
        g_sides[i ^ 1].i38 = 560;
        g_sides[i ^ 1].i3c = 224;
        if (g_1d4d918 & 0x80) {
            return (i == FUN_003114d0()) ? 1 : 2;
        }
        if (!(g_1d4d918 & 0x40000)) {
            break;
        }
        return 2;
    default:
        return 0;
    }
    return 0;
}
