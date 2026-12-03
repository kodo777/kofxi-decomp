#include "symbols.h"
#include "challenge.h"

extern char *side_getPointActorByIndex(int idx);
extern void array_setS16(short *arr, int idx, short val);

/* challenge_judgeCombo15 0x3565F0, 528 bytes */
/* desc: Challenge step handler that requires a combo count of at least 15 hits. */
int challenge_judgeCombo15(void)
{
    char *p;

    switch ((*(unsigned char *)&g_challenge.step)) {
    case 0:
        g_challenge.b30 = 1;
        (*(unsigned char *)&g_challenge.step) = (*(unsigned char *)&g_challenge.step) + 1;
        break;
    case 1:
        g_challenge.flags |= 0x01000000;
        g_challenge.w18 |= 1;
        g_sides[g_9e9720].i3c = 224;
        g_challenge.flags |= 0x40;
        p = side_getPointActorByIndex(g_9e9720);
        *(int *)(p + 1180) |= 0x60;
        array_setS16((short *)(p + 652), 0, 40);
        *(int *)(p + 1180) |= 0x200;
        if (g_sides[g_9e9720].b07 >= 15) {
            (*(unsigned char *)&g_challenge.step) = (*(unsigned char *)&g_challenge.step) + 1;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
            break;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 2;
        break;
    case 2:
        if (g_sides[g_9e9720].b07 == 0) return 1;
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) return 1;
        break;
    }
    return 0;
}
