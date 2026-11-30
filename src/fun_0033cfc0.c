#include "symbols.h"
extern void FUN_001271d0(void *dst, void *src, int n);

extern unsigned char g_9e9730;

typedef struct ListEnt33cfc0 {
    short pad0;
    unsigned short count;
    short v[1];
} ListEnt33cfc0;

/* practice_deleteInputAtCursor 0x33CFC0, 176 bytes */
/* desc: Removes the entry at the cursor from the current side's input list and steps the cursor back. */
void practice_deleteInputAtCursor(void)
{
    ListEnt33cfc0 *e = (ListEnt33cfc0 *)(&g_9e8b10 + g_9e9730 * 0x4B4);
    if (e->count > 0) {
        e->count--;
        if (e->count >= g_1dde8c8) {
            FUN_001271d0(&e->v[g_1dde8c8], &e->v[g_1dde8c8 + 1], (e->count - g_1dde8c8 + 1) * 2);
        }
    }
    if (g_1dde8c8 > 0) {
        g_1dde8c8--;
    }
}
