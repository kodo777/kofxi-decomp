#include "symbols.h"
#include "scene.h"

extern void FUN_00139560(int);
/* FUN_001394b0 0x1394b0, 176 bytes */
void FUN_001394b0(int a)
{
    if (g_4158a8 != 0) {
        int i;
        unsigned char *p = (unsigned char *)g_sides;
        for (i = 0; i < 2; i++) {
            p[0x14d] = p[0x150];
            p[0x14e] = p[0x151];
            p[0x14f] = p[0x152];
            p[0x16d] = p[0x170];
            p[0x16e] = p[0x171];
            p[0x16f] = p[0x172];
            p[0x18d] = p[0x190];
            p[0x18e] = p[0x191];
            p[0x18f] = p[0x192];
            p += 0x248;
        }
        side_setReady();
        scene_change(FUN_00139560, a);
    }
}
