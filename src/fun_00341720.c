#include "symbols.h"

extern int file_loadDataFile(char *path, int base, int off);

/* scene_GalleryViewerLoadPicture 0x341720, 208 bytes */
/* desc: Builds the GALLERY picture file name for the category and index and loads it. */
void scene_GalleryViewerLoadPicture(int arg0)
{
    char buf[32];

    if (g_1ddea78 == 0) {
        if (arg0 < 32) {
            FUN_001297c8(buf, s_405000, arg0 + 1);
        } else {
            FUN_001297c8(buf, s_405020, arg0 + 1);
        }
    } else if (g_1ddea78 == 1) {
        if (arg0 < 32) {
            FUN_001297c8(buf, s_405040, arg0 + 1);
        } else {
            FUN_001297c8(buf, s_405060, arg0 + 1);
        }
    } else {
        FUN_001297c8(buf, s_405080, arg0 + 1);
    }
    file_loadDataFile(buf, (int)g_1ddea58, 0x500000);
}
