#include "symbols.h"

extern int g_1d21e28, g_1d31e68;
extern int g_1d339a0[];
extern char g_1d32da0[], g_1d321a0[];
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* stage_uploadMeshTexture 0x309770, 336 bytes */
/* desc: Uploads the texture for a mesh's texture id (7 and up) unless that id was the last one uploaded. */
void stage_uploadMeshTexture(int a)
{
    unsigned int id = ((int *)a)[24];

    if (id != -1 && id >= 7 && id != g_1d31e68) {
        if (g_1d339a0[id] != 0) {
            FUN_0010cee0(0);
            FUN_001017f0(g_1d32da0 + id * 0x60, (void *)g_1d339a0[id]);
            FUN_00101150(0, 0);
            FUN_001017f0(g_1d321a0 + id * 0x60, (void *)g_1d33aa0[id]);
        } else {
            FUN_0010cee0(0);
            FUN_001017f0(g_1d32da0 + id * 0x60, (void *)g_1d33b20[id]);
            FUN_00101150(0, 0);
            FUN_001017f0(g_1d321a0 + id * 0x60, (void *)g_1d33aa0[id]);
        }
        g_1d31e68 = id;
        g_1d21e28 = g_1d21e28 + 1;
    }
}
