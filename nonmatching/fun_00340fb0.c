/* NON-MATCHING best attempt: best 87.1% (saved): parked 20261216: base (char *)(int)D_0105E880 (idiom of fun_00301ae0) stops symbol folding -> lui at,0x50/addu appears but +0x100000 folds to 0x60 (83.7%); a=(char*)(int)(a+0x500000); a+=0x100000 gives both chained lui at/addu like target but D lui/addiu scheduled first in v1, not a0 after lui v1 g68 (83.2%); chained-assignment form 81.8%. Next: keep the double-cast chain, vary locals/decl order so base gets a0 and the D lui is scheduled after g68's */
#include "symbols.h"

extern char *g_1ddea50;
extern char D_0105E880[];
extern char g_1dde970[];
extern char g_1dde910[];
void scene_GalleryViewerResetPacket(void);
void scene_GalleryViewerResetPacket_2(void);

/* FUN_00340fb0 0x340FB0, 208 bytes */
void FUN_00340fb0(void)
{
    char *a;
    g_1ddea64 = 0;
    g_1ddea60 = 1;
    g_1ddea74 = 1;
    a = D_0105E880;
    g_1ddea58 = (int *)a;
    a += 0x500000;
    g_1ddea50 = a;
    g_1ddea68 = 0;
    a += 0x100000;
    g_1ddea48 = a;
    g_1ddea40 = a;
    scene_GalleryViewerResetPacket();
    scene_GalleryViewerResetPacket_2();
    FUN_001014c8(&g_1dde970, 0x3480, 4, 0x13, 0, 0, 0x70, 0x50);
    FUN_001014c8(&g_1dde910, 0x3E80, 1, 0, 0, 0, 0x10, 0x10);
}
