#include "symbols.h"

extern char g_1d347a0[];
extern char g_nodes307c60[];
extern char g_nodes2_307c60[];

/* fun_003086d0 0x3086D0, 96 bytes */
/* desc: For every object record, resolves its referenced name and stores the result at offset 0x17c. */
void stage_linkObjectRefs(void)
{
    char *p;
    char *key;
    p = g_nodes307c60;
    key = *(char **)g_nodes2_307c60;
    while (key != 0) {
        *(int *)(*(char **)(p + 0x10) + 0x17c) = stage_findSiblingData(g_1d347a0, key);
        p += 0xc0;
        key = *(char **)(p + 0x10);
    }
}
