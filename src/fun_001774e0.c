#include "symbols.h"

extern short g_3637d8;
extern short g_3637f0;
extern unsigned char g_9bac60[];
extern char g_9bacf0[];
extern int g_9ba380[];
extern int g_9bad78;
extern void heap_arenaFree(int *id, unsigned addr);

/* result_onUnpackDone 0x1774e0, 192 bytes */
/* desc: Unpack completion callback that frees the packed data, updates the entry flags and advances the read cursor. */
void result_onUnpackDone(void)
{
    short idx = g_3637d8;
    char *p = g_9bacf0 + idx;

    if (*p != 0) {
        int *q = g_9ba380 + idx;
        if (*q != 0) {
            heap_arenaFree(&g_9bad78, *q);
            *q = 0;
        }
        {
            unsigned char *r;
            *p = 0;
            r = g_9bac60 + idx;
            *r |= 0x40;
            g_3637d8 = -1;
            *r &= 0xef;
        }
    }
    g_3637f0 = g_3637f0 + 1;
}
