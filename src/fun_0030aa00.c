#include "symbols.h"

extern int g_1d11de0;
extern int g_1d11de4;
extern int g_1d11de8;
extern char g_1d32000[];
extern char g_1d32040[];
extern char g_1d32080[];
extern int g_1d320c0;
extern void stage_collectDrawNodes(int *a, int n, int mask);

/* stage_drawLayers 0x30AA00, 320 bytes */
/* desc: For each of the three enabled view layers, collects matching nodes and draws opaque meshes, then draws the blended ones. */
void stage_drawLayers(int *p)
{
    clearTable_1d34520();
    if (g_1d34738 != -1 && g_1d11de0 == 0) {
        g_1d320c0 = (int)g_1d32000;
        stage_clearOpaqueDrawTable();
        stage_collectDrawNodes(p, *p, 1 << g_1d34738);
        stage_drawOpaqueMeshes();
    }
    if (g_1d34740 != -1 && g_1d11de4 == 0) {
        g_1d320c0 = (int)g_1d32040;
        stage_clearOpaqueDrawTable();
        stage_collectDrawNodes(p, *p, 1 << g_1d34740);
        stage_drawOpaqueMeshes();
    }
    if (g_1d34748 != -1 && g_1d11de8 == 0) {
        g_1d320c0 = (int)g_1d32080;
        stage_clearOpaqueDrawTable();
        stage_collectDrawNodes(p, *p, 1 << g_1d34748);
        stage_drawOpaqueMeshes();
    }
    stage_drawBlendedMeshes();
}
