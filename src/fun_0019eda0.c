#include "symbols.h"

typedef struct { unsigned char b; char pad[79]; } E80;
extern E80 D_9BB6F4[];
extern unsigned short g_9bb6b0[];
extern unsigned short g_9bb6b8[];
extern unsigned short g_9bb6c0[];

/* side_registerScoreRank 0x19EDA0, 208 bytes */
/* desc: Looks up the side's score rank and, if within the top 10, records it and flags the side as having a score ranking. */
void side_registerScoreRank(unsigned char a)
{
    int i = a;
    int r = menu_findScoreRank(g_sides[i].i44);
    if (r < 10) {
        unsigned char *p = &g_9bda58[i];
        unsigned char t;
        g_9bb828[i] = r;
        t = *p;
        D_9BB6F4[i].b = 0;
        g_9bb6b0[i] = 0;
        *p = t | 1;
        g_9bb6b8[i] = 0;
        g_9bb6c0[i] = 0;
    }
}
