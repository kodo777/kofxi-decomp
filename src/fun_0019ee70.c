#include "symbols.h"

typedef struct { unsigned char b; char pad[79]; } E80;
extern E80 D_9BB6F4[];

/* desc: Looks up the side's win-streak rank and, if within the top 10, records it and flags the side as having a streak ranking. */
void side_registerStreakRank(unsigned char a)
{
    int i = a;
    int r = menu_findStreakRank(g_sides[i].h14);
    if (r < 10) {
        unsigned char *p = &g_9bda58[i];
        unsigned char t;
        g_9bb820[i] = r;
        t = *p;
        D_9BB6F4[i].b = 0;
        *p = t | 2;
    }
}
