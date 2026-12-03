#include "symbols.h"

extern char g_9bad78[];
extern short g_9ba7d0;
extern char *g_9ba7a0p;
extern void *heap_arenaAlloc(void *, int);
extern void mem_setHalves(void *, int, int);

/* result_allocResIndexTable 0x176AE0, 272 bytes */
/* desc: Counts the read and vtrans commands in a script, allocates the index table and returns the script offset. */
int result_allocResIndexTable(char *p)
{
    int a;
    int b;
    int off = *(int *)(p + 12);
    char *q = p + off;
    char c;
    unsigned sz;
    b = 0;
    a = 0;
    do {
        c = *q;
        if ((unsigned)(c - 9) < 2 && g_9ba7a0 == 0)
            *(char **)&g_9ba7a0 = q;
        if (c == 0x15)
            b++;
        else if (c == 0x18)
            a++;
        if (c == 9 || c == 0x1c)
            q += 2;
        else
            q += 4;
    } while (c != 0xb);
    a = (a < b) ? b : a;
    sz = (a + 1) * 4;
    g_9ba7b0 = heap_arenaAlloc(g_9bad78, sz);
    mem_setHalves(g_9ba7b0, -1, sz >> 1);
    g_9ba7d0 = a;
    return off;
}
