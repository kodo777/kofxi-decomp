#include "symbols.h"
#include "camera.h"

/* FUN_00149960 0x149960, 144 bytes */
int FUN_00149960(unsigned short *a, unsigned char *b)
{
    unsigned int x = a[0];
    unsigned int y = a[1];

    if (b[0x8c] & 2) {
        if (x != 0) {
            *(short *)b = g_stage.marginLeft + (y & 0xffff);
        } else {
            *(short *)b = g_cam.marginLeft + (y & 0xffff);
        }
    } else if (x != 0) {
        *(short *)b = g_stage.marginRight - (y & 0xffff);
    } else {
        *(short *)b = g_cam.marginRight - (y & 0xffff);
    }
    *(int *)(b + 0x48) = 0;
    return 2;
}
