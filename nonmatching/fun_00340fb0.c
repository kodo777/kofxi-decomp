/* NON-MATCHING best attempt: best 87.1%: retry 20261127: char* local a = D_0105E880; a += 0x500000; a += 0x100000 -> 87.1% but CW folds the symbol (lui %hi(D+0x500000)) instead of lui at/addu; literal (char*)0x0105E880 80.5% (folds to 0x155e880 ori); read-back of g_1ddea58 again 83.2% (base v1). Untried: base via a non-constant source (function-static ptr, array-of-pointer table), -O sweep pragma, volatile on g_1ddea58 */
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
