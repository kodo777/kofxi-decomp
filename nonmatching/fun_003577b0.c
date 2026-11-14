/* NON-MATCHING best attempt: best 88.4%: only the prologue RMW scheduling of (*(int *)&g_challenge.flags)/(*(int *)&g_challenge.w18) differs (target loads ee4 first, stores ee8 before ee4); branches/switch match with (a&0x80)||(a&0x40000) form. Tried statement order, temps, volatile (worse), int vs unsigned, hoisting g_9e9720 into a local. Scheduling unchanged by source order. */
#include "symbols.h"
#include "challenge.h"

extern char *FUN_0018a040(void);
extern void array_setS16(short *arr, int idx, short val);

/* FUN_003577b0 0x3577B0, 528 bytes */
int FUN_003577b0(void)
{
    char *p;
    int i;
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b30 = 1;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        (*(int *)&g_challenge.w18) |= 1;
        (*(int *)&g_challenge.flags) |= 0x01000000;
        (*(int *)&g_challenge.flags) |= 0x40;
        i = g_9e9720;
        g_sides[i].i3c = 224;
        p = FUN_0018a040();
        *(unsigned int *)(p + 0x49c) |= 0x60;
        array_setS16((short *)(p + 0x28c), 0, 40);
        *(unsigned int *)(p + 0x49c) |= 0x200;
        if (g_sides[g_9e9720].b07 >= 20) {
            (*(unsigned char *)&g_challenge.step) += 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        } else {
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        }
        break;
    case 2:
        if (g_sides[g_9e9720].b07 == 0) return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        break;
    }
    return 0;
}
