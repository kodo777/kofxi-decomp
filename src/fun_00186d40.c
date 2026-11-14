#include "symbols.h"
#include "camera.h"

extern char *FUN_00189fe0(int p);
extern void FUN_00186e70(char *o);
extern void FUN_001681e0(char *o);
extern void FUN_0016abf0(char *o);
extern void FUN_00185fb0(char *o);

/* FUN_00186d40 0x186D40, 208 bytes */
void FUN_00186d40(char *a)
{
    char *o = FUN_00189fe0(*(int *)(*(char **)(a + 16) + 220));
    short x;
    FUN_00186e70(o);
    *(unsigned short *)(o + 932) |= 0x20;
    FUN_001681e0(o);
    *(int *)(o + 624) |= 4;
    *(unsigned char *)(o + 140) |= 0x3c;
    x = *(short *)o;
    if (x < g_cam.viewLeft) {
        *(short *)o = g_cam.viewLeft - 320;
    } else if (g_cam.viewRight < x) {
        *(short *)o = g_cam.viewRight + 320;
    }
    if (*(unsigned short *)(o + 242) != 0xffff) {
        *(unsigned short *)(o + 240) = *(unsigned short *)(o + 242);
        FUN_0016abf0(o);
    }
    FUN_00185fb0(o);
}
