/* NON-MATCHING best attempt: best 94.6%: addiu %lo(g_1d4d970) scheduled before lui 0x1000/lui hi(g_1d4d948) (target after), n in r8 vs target r12; same as sibling 0x307630. Retry tried: operand order, 192-byte struct array index, volatile g_1d4d948 (unchanged 94.6%), volatile __int128 g_1d4d960 (needs a cast at the &g_1d4d960 call arg, not tested). Struct grouping 960/970 ruled out: the target uses separate lui/addiu pairs for 960 and 970. Untried: permuter */
/* NON-MATCHING best attempt: best 94.6%: same as sibling 0x307630; scheduler puts addiu %lo(g_1d4d970) before lui 0x1000/lui hi(g_1d4d948) (target after). Tried temp v, local base ptr b, reordering load before sq (55%) */
/* this attempt keeps its own declaration of FUN_0010cee0 (it clashes with symbols.h): symbols.h's is renamed out of the way */
#define FUN_0010cee0 FUN_0010cee0_symbols_h
#include "symbols.h"
#include "ee_hw.h"
#undef FUN_0010cee0
extern void FUN_0010cee0(int, void *);
extern void pause_resetCommandListPacket(void);

typedef struct { __int128 q[12]; } Pkt192;

/* FUN_00311eb0 0x311EB0, 160 bytes */
void FUN_00311eb0(void)
{
    int *p;
    int n;
    g_1d4d960 = 0;
    n = g_1d4d948;
    *(int *)&g_1d4d960 = n * 12 + 0x10000000;
    p = (int *)&((Pkt192 *)g_1d4d970)[n];
    *(__int128 *)p = 0;
    *p = 0x70000000;
    FUN_0010cee0(0, p);
    FUN_00102810(g_9be688, &g_1d4d960);
    while (EE_HW_R32(D2_CHCR) & 0x100) {}
    pause_resetCommandListPacket();
}
