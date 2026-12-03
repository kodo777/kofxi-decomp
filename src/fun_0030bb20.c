#include "symbols.h"

extern char g_nodes307c60[];
extern char g_nodes2_307c60[];
extern void FUN_0010cee0(int a);
extern void FUN_00127120(int a, int b, int c);

/* fun_0030bb20 0x30BB20, 112 bytes */
/* desc: For each stage node with a working vertex buffer, copies the source vertex data back over it. */
void stage_resetMeshVertices(void)
{
    char *p;
    char *n;
    p = g_nodes307c60;
    FUN_0010cee0(0);
    n = *(char **)g_nodes2_307c60;
    while (n != 0) {
        if (*(int *)(n + 0x118) != 0)
            FUN_00127120(*(int *)(n + 0x118), *(int *)(n + 0x114), *(int *)(n + 0x110) << 4);
        p += 0xc0;
        n = *(char **)(p + 0x10);
    }
}
