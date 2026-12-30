#include "symbols.h"

/* actor_getDamageLevel 0x190D70, 96 bytes */
/* desc: Classifies a negative damage amount into level 1, 2 or 3 (0 for none). */
int actor_getDamageLevel(int dmg)
{
    short a = dmg;
    int r = 0;
    if (a <= -1 && a >= -10) return 1;
    if (a < -10 && a >= -30) return 2;
    if (a < -30) r = 3;
    return r;
}
