/* NON-MATCHING best attempt: best 98.8%: case 0 as loop 'r = 0; for (k = 1; k < 3; k++) r += g_sides[i].member[(&g_sides[i].b28)[k]].s08;' (92.2% -> 98.8%, same size, CSEs the b28 base like target; k=0..1 over &b29 gave 98.6%). Remaining regalloc only: case 0 i*0x248 temp in a4 vs target t0; cases 1/2 i*0x248 in a3 vs target a1 (b29 vs (&b28)[1] in cases 1/2: no change). Next: permuter, or opt_common_subs off / loop form for cases 1/2 */
#include "symbols.h"
#include "scene.h"

extern int actor_requestScriptJump(char *p, unsigned short v);
extern unsigned short math_compareOp(int a, int b, int c);

/* FUN_00148170 0x148170, 368 bytes */
int FUN_00148170(unsigned short *a, char *b)
{
    int i = (*(unsigned int *)(b + 0xdc) & 0xc) >> 2;
    unsigned short t = a[3];
    unsigned short v = a[0];
    short n = a[1];
    unsigned short x = a[2];
    int r;
    switch (t) {
    case 0:
        {
            int k;
            r = 0;
            for (k = 1; k < 3; k++) {
                r += g_sides[i].member[(&g_sides[i].b28)[k]].s08;
            }
        }
        break;
    case 1:
        r = g_sides[i].member[(&g_sides[i].b28)[1]].s08;
        break;
    case 2:
        r = g_sides[i].member[(&g_sides[i].b28)[2]].s08;
        break;
    }
    if (math_compareOp(r, n, x) != 0) {
        actor_requestScriptJump(b, v);
    }
    return 4;
}
