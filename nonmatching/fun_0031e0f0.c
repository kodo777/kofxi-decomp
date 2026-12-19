/* NON-MATCHING best attempt: best 89.9% (1024 vs 1000 bytes): fixed since 81.5%: g_9cb280 if inverted (if (g!=0) divide else plain) gives the target's then=divide layout; tail-1 quad is a separate symbol g_70000710 (declared __int128 in symbols.h; lui per access, value 0x70000000 not CSEd with the address); s = y*16+0x7100; s = ((s-0x8000)*448)/480+0x8000 two statements stops the -0xf00 fold; switch default:v=1/case 0:v=1/case 1: case 2: v=2 (case 1 before 2 gives the target's compare order 2 then 1). v=1 init + empty case 0 was worse (83.8%: drops default/case0 b blocks). ((__int128*)g_700000d0)[20*5] hoisted the address into s1 (worse). Still differs: both g_9cb280 ifs use beqz+nop where target has beqzl with else's first insn (sll) in the slot (+24 bytes of nops: try no_branch_likely off / pragma, or else-block shape), switch case-2/1 block lacks the target's b to the join with li v=2 in its slot (ours falls through + nop), constants/v in a1 vs v1, x/y in a0/v1 vs a1/a0 (colorsolve: declare/create y before v) */
#include "symbols.h"
#include "ee_hw.h"

extern void FUN_0010cee0();
extern void FUN_00102810();

typedef struct { float x, y, f; int pad; unsigned char t; } E31e;
typedef struct { E31e *list; float key; } A31e;

/* FUN_0031e0f0 0x31E0F0, 1008 bytes */
#pragma push
#pragma opt_rebuildconditionals off
void FUN_0031e0f0(A31e *a)
{
    int i;
    int n = 0;
    E31e *e = a->list;
    float key = a->key;
    g_1dc0370 = (int *)g_700000d0;
    for (i = 0; i < 100; i++, e++) {
        if (e->f == key) {
            int v;
            int x, y, s;
            int *q;
            switch (e->t) {
            default:
                v = 1;
                break;
            case 0:
                v = 1;
                break;
            case 1:
            case 2:
                v = 2;
                break;
            }
            x = (int)e->x;
            y = (int)e->y;
            if (v == 2) {
                x -= 1;
                y -= 1;
            }
            q = g_1dc0370;
            *(long long *)q = 0x40034000LL << 32 | 0x8001;
            *(long long *)(q + 2) = 0x5151;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = 255;
            g_1dc0370[1] = 255;
            g_1dc0370[2] = 255;
            g_1dc0370[3] = 128;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = x * 16 + 0x6c00;
            if (g_9cb280 != 0) {
                s = y * 16 + 0x7100;
                s = ((s - 0x8000) * 448) / 480 + 0x8000;
            }
            else
                s = y * 16 + 0x7100;
            g_1dc0370[1] = s;
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = 255;
            g_1dc0370[1] = 255;
            g_1dc0370[2] = 255;
            g_1dc0370[3] = 128;
            q = g_1dc0370; g_1dc0370 = q + 4; q[4] = (x + v) * 16 + 0x6c00;
            if (g_9cb280 != 0) {
                s = (y + v) * 16 + 0x7100;
                s = ((s - 0x8000) * 448) / 480 + 0x8000;
            }
            else
                s = (y + v) * 16 + 0x7100;
            n++;
            g_1dc0370[1] = s;
            g_1dc0370[2] = -22477;
            g_1dc0370[3] = 0;
            g_1dc0370 += 4;
            if (n >= 20) {
                g_700000c0 = 0;
                *(int *)&g_700000c0 = 20 * 5 + 0x10000000;
                g_70000710 = 0;
                *(int *)&g_70000710 = 0x70000000;
                FUN_0010cee0(0);
                FUN_00102810(g_9be688, &g_700000c0);
                while (EE_HW_R32(D2_CHCR) & 0x100) ;
                n = 0;
            }
        }
    }
    if (n != 0) {
        g_700000c0 = 0;
        *(int *)&g_700000c0 = n * 5 + 0x10000000;
        ((__int128 *)g_700000d0)[n * 5] = 0;
        *(int *)&((__int128 *)g_700000d0)[n * 5] = 0x70000000;
        FUN_0010cee0(0);
        FUN_00102810(g_9be688, &g_700000c0);
        while (EE_HW_R32(D2_CHCR) & 0x100) ;
    }
}
#pragma pop
