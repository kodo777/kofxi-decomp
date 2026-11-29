#include "symbols.h"

extern float rand_unitFloat(void);
extern unsigned char g_3dc970[];

/* com_pickCounterAttackType 0x13E340, 256 bytes */
/* desc: Picks one of four counter attacks by random weights chosen from the attacker's move class. */
int com_pickCounterAttackType(unsigned char *p)
{
    int w[4];
    int sum;
    int i;
    int r;

    int t = g_3dc970[p[0x204]];
    switch (t) {
    case 1:
        w[1] = 86; w[0] = 40; w[3] = 90; w[2] = 40;
        break;
    default:
    case 2:
        w[0] = 64; w[1] = 64; w[2] = 64; w[3] = 64;
        break;
    case 3:
        w[0] = 72; w[2] = 72; w[1] = 56; w[3] = 56;
        break;
    }
    sum = 0;
    r = (int)(256.0f * rand_unitFloat());
    for (i = 0; i < 4; i++) {
        sum += w[i];
        if (sum >= r) break;
    }
    if (i >= 4) i = 3;
    return i;
}
