#include "symbols.h"
extern void FUN_001271d0(void *dst, void *src, int n);

extern unsigned char g_9e9730;

typedef struct ListEnt33cfc0 {
    short pad0;
    unsigned short count;
    short v[1];
} ListEnt33cfc0;

/* FUN_0033cfc0 0x33CFC0, 176 bytes */
void FUN_0033cfc0(void)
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
