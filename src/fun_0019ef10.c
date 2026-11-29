#include "symbols.h"

extern float rand_unitFloat(void);
extern short g_9bda68;

/* side_pickRouteEvent 0x19EF10, 336 bytes */
/* desc: chooses a value 0..5 from a side's performance counters, which the scene dispatcher uses to select a route event */
int side_pickRouteEvent(int a)
{
    Side *s = &g_sides[a];
    int v = ((unsigned short *)s)[0x22 / 2];
    int r;

    if (v >= 2 && s->h24 == 0 && s->h26 == 0 && g_9bda68 < 10801 && g_9bda90[a] == 0)
        return 2;
    if (v + ((unsigned short *)s)[0x20 / 2] >= 6 && s->h24 == 0 && s->h26 == 0) {
        r = (int)(20.0f * rand_unitFloat());
        switch (r % 2) {
        case 0:
            return 5;
        default:
            return 4;
        }
    }
    if (v > 0 && g_9bda68 < 10801 && g_9bda90[a] == 0)
        return 1;
    return 3;
}
