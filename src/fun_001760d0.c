#include "symbols.h"

typedef struct {
    short a, b, c;
    unsigned char p, q;
    char pad[6];
} Rec;

typedef struct {
    short h0, h1, h2;
    Rec r[16];
} Grp;

extern Grp g_unk9B9E60[4];

/* side_clearDamageRecords 0x1760D0, 240 bytes */
/* desc: Zeroes the four damage record groups that side_pushDamageRecord fills. */
void side_clearDamageRecords(void)
{
    int j, i;
    for (i = 0; i < 4; i++) {
        Grp *g = &g_unk9B9E60[i];
        g->h0 = 0;
        g->h1 = 0;
        g->h2 = 0;
        for (j = 0; j < 16; j++) {
            g->r[j].a = 0;
            g->r[j].b = 0;
            g->r[j].p = 0;
            g->r[j].q = 0;
            g->r[j].c = 0;
        }
    }
}
