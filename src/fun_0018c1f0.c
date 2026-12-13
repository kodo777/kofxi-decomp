#include "symbols.h"

extern short actor_getHealth(unsigned int a);
extern float g_c1f0_0, g_c1f0_1, g_c1f0_2, g_c1f0_3, g_c1f0_4, g_c1f0_5;

/* desc: Returns a damage scale looked up from the actor's remaining health percentage. */
float actor_getHealthDamageScale(unsigned int a)
{
    float tbl[6];
    float t;
    int i;

    tbl[0] = g_c1f0_0;
    tbl[1] = g_c1f0_1;
    tbl[2] = g_c1f0_2;
    tbl[3] = g_c1f0_3;
    tbl[4] = g_c1f0_4;
    tbl[5] = g_c1f0_5;
    t = 100.0f * ((float)actor_getHealth(a) / 112.0f);
    for (i = 0; i < 3; i++) {
        if (((t >= tbl[i * 2]) ^ 1) == 0) {
            return tbl[i * 2 + 1];
        }
    }
    return 1.0f;
}
