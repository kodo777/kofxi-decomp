#include "symbols.h"

typedef struct {
    short x, y;
    char pad4[10];
    short ex, ey;
    char pad12[0x2a];
    short bx, by;
    int dx, dy;
    char pad48[0x44];
    unsigned char fl8c;
    char pad8d[0x1e3];
    unsigned int f270;
} Ent161;

/* actor_applyMirrorOffsets 0x161570 */
/* desc: For each listed actor, recomputes flagged positions as base plus or minus twice the delta by facing bits and copies the
 * result. */
void actor_applyMirrorOffsets(void)
{
    unsigned int i;
    i = 0;
    if (g_9b6dc0 != 0) {
        do {
            Ent161 *e = (Ent161 *)g_9b6bc0[i];
            if (!(e->f270 & 0x92400)) {
                if (((unsigned char *)e)[0x30] & 4) {
                    if (e->fl8c & 2)
                        e->x = e->bx + e->dx * 2;
                    else
                        e->x = e->bx - e->dx * 2;
                }
                if (((unsigned char *)e)[0x31] & 4) {
                    if (e->fl8c & 1)
                        e->y = e->by + e->dy * 2;
                    else
                        e->y = e->by - e->dy * 2;
                }
            }
            e->ex = e->x;
            e->ey = e->y;
            i++;
        } while (i < g_9b6dc0);
    }
}
