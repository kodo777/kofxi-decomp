/* NON-MATCHING best attempt: best 96.6%: for (i = 0, s = g_sides; ...) fixed prologue order (91.2 -> 96.6). Left: stack slots of i/s swapped (target i@0xb0 s@0xa0), r&8 in a1 not a0, actor in a0 not v1 (target coalesces pp[30] and actor in v1, temps s4-s6). Tried also: sibling form if(pp[30]) a=pp[30][4] (91.1), no lo/hi/cur locals with non-volatile g_cam (same code). Next: decl order of i vs s, do-while loops, s++ in for-increment */
/* NON-MATCHING best attempt: best 96.6%: `for (i = 0, s = g_sides; ...)` fixed the prologue order (91.2 -> 96.6). Left: stack slots of i/s swapped (target i@0xb0, s@0xa0),
 * r&8 in a1 not a0, actor ptr in a0 not v1 (target coalesces pp[30] and actor in v1, temps in s4-s6). No-locals/non-volatile g_cam form gives the same code. */
#include "symbols.h"
#include "camera.h"
#include "stage.h"

extern unsigned char FUN_0031f480(void);

/* FUN_00161680 0x161680, 608 bytes */
void FUN_00161680(void)
{
    unsigned char *a;
    unsigned char f;
    unsigned int x;
    unsigned int y;
    int r;
    int **pp;
    Side *s;
    int j;
    int i;

    f = 0;
    x = 0;
    y = 0;
    r = FUN_0031f480() & 0xff;
    for (i = 0, s = g_sides; i < 4; i++) {
        pp = (int **)s;
        for (j = 0; j < 3; j++) {
            a = (unsigned char *)pp[30];
            if (a != 0) {
                a = (unsigned char *)((int *)a)[4];
                if (!(r & 8) && !(a[0x8c] & 0x20)) {
                    if (g_cam.marginLeft >= *(short *)a) {
                        *(int *)(a + 0x50) = g_cam.marginLeft - *(short *)a;
                        *(short *)a = g_cam.marginLeft;
                        f |= 1;
                        if (g_9b4528 == 0) g_9b4528 = *(unsigned int *)(a + 0xdc);
                        if (x == 0) x = *(unsigned int *)(a + 0xdc);
                    } else if (*(short *)a >= g_cam.marginRight) {
                        *(int *)(a + 0x50) = g_cam.marginRight - *(short *)a;
                        *(short *)a = g_cam.marginRight;
                        f |= 2;
                        if (g_9b452c == 0) g_9b452c = *(unsigned int *)(a + 0xdc);
                        if (y == 0) y = *(unsigned int *)(a + 0xdc);
                    } else {
                        if (g_9b4528 == *(unsigned int *)(a + 0xdc)) g_9b4528 = x;
                        if (g_9b452c == *(unsigned int *)(a + 0xdc)) g_9b452c = y;
                    }
                }
                if (!(a[0x8c] & 0x10) && (*(int *)(a + 0x1c) != 0 || *(int *)(a + 0x24) != 0)) {
                    if (*(short *)(a + 2) >= g_stage.marginBottom) {
                        *(int *)(a + 0x54) = g_stage.marginBottom - *(short *)(a + 2);
                        *(short *)(a + 2) = g_stage.marginBottom;
                    }
                }
            }
            pp++;
        }
        s++;
    }
    if (!(f & 1)) g_9b4528 = 0;
    if (!(f & 2)) g_9b452c = 0;
}
