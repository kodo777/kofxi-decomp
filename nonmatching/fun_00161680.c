/* NON-MATCHING best attempt: best 91.2%: same instruction count; register allocation differs (target keeps actor ptr in v1 and temps in s4-s6, r&8 hoisted separate from r in v1; ours uses v1 temps, a1 for actor). Tried: single var for ptr, local decl order, int/uchar r, volatile short globals, lbu via unsigned char */
#include "symbols.h"
#include "camera.h"

extern unsigned char FUN_0031f480(void);

#define V1C (*(volatile short *)&g_cam.marginLeft)
#define V1E (*(volatile short *)&g_cam.marginRight)

/* FUN_00161680 0x161680, 608 bytes */
void FUN_00161680(void)
{
    unsigned char *a;
    short lo;
    short hi;
    short cur;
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
    s = g_sides;
    for (i = 0; i < 4; i++) {
        pp = (int **)s;
        for (j = 0; j < 3; j++) {
            a = (unsigned char *)pp[30];
            if (a != 0) {
                a = (unsigned char *)((int *)a)[4];
                if (!(r & 8) && !(a[0x8c] & 0x20)) {
                    lo = V1C;
                    cur = *(short *)a;
                    if (lo >= cur) {
                        *(int *)(a + 0x50) = lo - cur;
                        *(short *)a = V1C;
                        f |= 1;
                        if (g_9b4528 == 0) g_9b4528 = *(unsigned int *)(a + 0xdc);
                        if (x == 0) x = *(unsigned int *)(a + 0xdc);
                    } else {
                        hi = V1E;
                        if (cur >= hi) {
                            *(int *)(a + 0x50) = hi - cur;
                            *(short *)a = V1E;
                            f |= 2;
                            if (g_9b452c == 0) g_9b452c = *(unsigned int *)(a + 0xdc);
                            if (y == 0) y = *(unsigned int *)(a + 0xdc);
                        } else {
                            if (g_9b4528 == *(unsigned int *)(a + 0xdc)) g_9b4528 = x;
                            if (g_9b452c == *(unsigned int *)(a + 0xdc)) g_9b452c = y;
                        }
                    }
                }
                if (!(a[0x8c] & 0x10) && (*(int *)(a + 0x1c) != 0 || *(int *)(a + 0x24) != 0)) {
                    short t = (*(volatile short *)&g_stage.marginBottom);
                    short u = *(short *)(a + 2);
                    if (u >= t) {
                        *(int *)(a + 0x54) = t - u;
                        *(short *)(a + 2) = (*(volatile short *)&g_stage.marginBottom);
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
