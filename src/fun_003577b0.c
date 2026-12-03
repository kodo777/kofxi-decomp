#include "symbols.h"
#include "challenge.h"

extern char *side_getPointActorByIndex(int idx);
extern void array_setS16(short *arr, int idx, short val);

/* challenge_judgeCombo20 0x3577B0, 528 bytes */
/* desc: Challenge step handler that requires a combo count of at least 20 hits. */
int challenge_judgeCombo20(void)
{
    char *p;
    int i;
    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b30 = 1;
        (*(unsigned char *)&g_challenge.step) += 1;
        break;
    case 1:
        g_challenge.flags |= 0x01000000;
        g_challenge.w18 |= 1;
        g_challenge.flags |= 0x40;
        i = g_9e9720;
        g_sides[i].i3c = 224;
        p = side_getPointActorByIndex(i);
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
