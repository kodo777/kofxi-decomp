#include "symbols.h"

extern unsigned char g_415c58;
extern unsigned char g_415c50;

/* practice_applySideControl 0x33A790, 320 bytes */
/* desc: Sets each team member's control flags to player or computer according to the practice options and the controlling side. */
void practice_applySideControl(void)
{
    int i, j;
    g_415c58 = g_gameOpts.o1;
    g_415c50 = 4;
    g_415c60 = 3;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            int *p = g_sides[i].memberPtr[j];
            if (p) {
                volatile int *q = (volatile int *)p[4];
                unsigned char t;
                q[0xdc / 4] &= ~0x300;
                t = *(volatile unsigned char *)&g_practice.o0;
                if (t == 2) {
                    q[0xdc / 4] |= 0x200;
                    g_sides[i].b0a = 2;
                } else if (t == 1) {
                    q[0xdc / 4] |= 0x100;
                    g_sides[i].b0a = 1;
                } else if (i == g_9e9748) {
                    q[0xdc / 4] |= 0x100;
                    g_sides[i].b0a = 1;
                } else if (*(volatile unsigned char *)&g_practice.o2 == 7) {
                    q[0xdc / 4] |= 0x100;
                    g_sides[i].b0a = 1;
                } else {
                    q[0xdc / 4] |= 0x200;
                    g_sides[i].b0a = 2;
                }
            }
        }
    }
}
