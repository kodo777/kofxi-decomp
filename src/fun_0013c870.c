#include "symbols.h"

extern float rand_unitFloat(void);

/* com_chooseShiftPartner 0x13c870, 272 bytes */
/* desc: One time in four, picks the team member with the most health as the switch target and flags a pending switch. */
void com_chooseShiftPartner(char *arg0)
{
    if ((int)(4.0f * rand_unitFloat()) == 0) {
        int i;
        int side = (*(unsigned int *)(arg0 + 0xdc) & 0xc) >> 2;
        int best = 0;
        int sel = g_sides[side].b03;
        for (i = 0; i < g_sides[side].b05; i++) {
            int v = g_sides[side].member[(&g_sides[side].b28)[i]].s08;
            if (best < v) {
                best = v;
                sel = i;
            }
        }
        *(unsigned char *)(arg0 + 0x25d) = (&g_sides[side].b28)[sel];
        *(unsigned int *)(arg0 + 0x23c) |= 0x8000;
    }
}
