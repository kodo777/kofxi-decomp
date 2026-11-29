#include "symbols.h"
#include "scene.h"

/* side_applyMemberStateRequests 0x17D950, 368 bytes */
/* desc: Switches each member task with a pending request to the new state's handler and runs that state's entry hook. */
void side_applyMemberStateRequests(unsigned char *p)
{
    int i;
    for (i = 0; i < g_sides[*p].b05; i++) {
        unsigned char v = p[i + 10];
        if (v != 0xFF && *(int *)((char *)&g_sides[*p] + i * 4 + 0x6C) != 0) {
            scene_change(g_tbl_363bc0[v], *(int *)((char *)&g_sides[*p] + i * 4 + 0x6C));
            g_tbl_363b40[v](g_sides[*p].memberPtr[i][4], *p);
            p[i + 7] = p[i + 4];
            p[i + 4] = v;
            p[i + 10] = 0xFF;
            p[i + 1]++;
        }
    }
}
