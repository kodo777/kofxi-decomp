#include "symbols.h"
extern void FUN_001271d0(void *dst, void *src, int n);

extern unsigned char g_9e9730;


/* practice_deleteInputAtCursor 0x33CFC0, 176 bytes */
/* desc: Removes the entry at the cursor from the current side's input list and steps the cursor back. */
void practice_deleteInputAtCursor(void)
{
    InputList *e = &g_9e8b10[g_9e9730];
    if (e->len > 0) {
        e->len--;
        if (e->len >= g_1dde8c8) {
            FUN_001271d0(&e->data[g_1dde8c8], &e->data[g_1dde8c8 + 1], (e->len - g_1dde8c8 + 1) * 2);
        }
    }
    if (g_1dde8c8 > 0) {
        g_1dde8c8--;
    }
}
