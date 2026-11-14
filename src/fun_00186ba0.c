#include "symbols.h"
#include "camera.h"

extern char *FUN_00189fe0(int p);
extern void FUN_00186e70(char *o);
extern void FUN_001681e0(char *o);
extern void FUN_0016abf0(char *o);
extern void FUN_00185fb0(char *o);
extern short FUN_00181ac0(char *o);
extern short FUN_00149df0(char *o);
extern int side_getMemberM01(int);
extern void *charRes_get(int);

/* FUN_00186ba0 0x186BA0, 416 bytes */
void FUN_00186ba0(char *a)
{
    char *o;
    unsigned char s;
    int t;
    short x;
    short r;
    s = 1;
    o = FUN_00189fe0(*(int *)(*(char **)(a + 16) + 220));
    FUN_00186e70(o);
    *(unsigned short *)(o + 932) |= 0x20;
    FUN_001681e0(o);
    *(int *)(o + 624) |= 4;
    x = *(short *)o;
    if (x < g_cam.viewLeft) {
        *(short *)o = g_cam.viewLeft - 320;
    } else if (g_cam.viewRight < x) {
        *(short *)o = g_cam.viewRight + 320;
    }
    if (*(int *)(o + 1176) & 0x08000000) {
        t = *(int *)(o + 224);
        *(int *)(o + 228) = t;
        *(unsigned short *)(o + 234) = side_getMemberM01(t) & 0xff;
        *(void **)(o + 156) = charRes_get(*(unsigned short *)(o + 234));
        *(int *)(o + 1176) &= ~0x08000000;
        *(unsigned short *)(o + 240) = *(unsigned short *)(o + 232);
        FUN_0016abf0(o);
        s = 0;
    }
    if (s) {
        r = FUN_00181ac0(o);
        if (r != -1) {
            *(short *)(o + 240) = r;
            FUN_0016abf0(o);
            s = 0;
        }
    }
    if (s) {
        r = FUN_00149df0(o);
        if (r != -1) {
            *(short *)(o + 240) = r;
            FUN_0016abf0(o);
            s = 0;
        }
    }
    if (s) {
        if (*(unsigned short *)(o + 242) != 0xffff) {
            *(unsigned short *)(o + 240) = *(unsigned short *)(o + 242);
            FUN_0016abf0(o);
        }
    }
    FUN_00185fb0(o);
}
