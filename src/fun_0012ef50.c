#include "symbols.h"

typedef struct TblEnt3ec {
    unsigned char b0, b1, b2, b3;
    unsigned char *p;
    unsigned char b8, b9, b10, b11;
} TblEnt3ec;

extern const TblEnt3ec g_3dc1c0[];
typedef struct { char pad[658]; unsigned char idx; } S12ef50;

/* actor_setColorEffectByPriority 0x12EF50, 80 bytes */
/* desc: Replaces the current color effect index only if the new table entry's value is at least the current one's. */
void actor_setColorEffectByPriority(S12ef50 *a, int b)
{
    if (g_3dc1c0[a->idx].b0 <= g_3dc1c0[b].b0)
        *(short *)&a->idx = b;
}
