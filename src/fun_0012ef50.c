#include "symbols.h"

typedef struct { unsigned char v; char pad[11]; } T3dc1c0;
extern T3dc1c0 g_3dc1c0[]; /* 0x3DC1C0, stride 12 */
typedef struct { char pad[658]; unsigned char idx; } S12ef50;

/* actor_setColorEffectByPriority 0x12EF50, 80 bytes */
/* desc: Replaces the current color effect index only if the new table entry's value is at least the current one's. */
void actor_setColorEffectByPriority(S12ef50 *a, int b)
{
    if (g_3dc1c0[a->idx].v <= g_3dc1c0[b].v)
        *(short *)&a->idx = b;
}
