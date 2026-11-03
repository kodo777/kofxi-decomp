/* NON-MATCHING best attempt: best 92.6%: loop and sizes match (136 bytes); remaining diff is load order: target does lbu a1->0x19 before lbu g_9bb570 (with lui for g after the sw) and reuses the loaded g in addiu -1, ours loads g first. Tried operand swap, local copy of g early/late, store order, do/for loops. */
#include "symbols.h"

/* FUN_0017ab20 0x17AB20, 144 bytes */
int FUN_0017ab20(int a0, char *a1)
{
    signed char *p = (signed char *)g_9bb580;
    int i;
    unsigned char cnt;

    *(unsigned int *)(a1 + 0xb8) |= 0x80;
    cnt = g_9bb570;
    g_9bb580[*(unsigned char *)(a1 + 0x19) * 2] = 0;
    if (*(unsigned char *)(a1 + 0x19) == cnt) {
        g_9bb570 = cnt - 1;
        for (i = 0; i < g_9bb570; i++, p += 2) {
            if (!!*p) {
                g_9bb570 = i;
                break;
            }
        }
    }
    return a0 + 2;
}
