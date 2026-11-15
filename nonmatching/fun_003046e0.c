/* NON-MATCHING best attempt: best 99.3%: only regalloc differs in the buf (non-g_1d11500) loop (counter a2/a1 vs target a3, ptr a0/a1 vs t0, limit a0 vs a2); same as sibling 0x304290. tried shared/separate i,j, register, decl order */
#include "symbols.h"
#include "camera.h"

extern unsigned char g_1d11500;
extern long fptodp(float f);
extern void FUN_0019f3b0(long d, int a, int b);
extern void FUN_0019f3d0(void);
extern void FUN_0019f410(float *p, int n);
extern void FUN_0019f3c0(float *p, long d, int n);

/* FUN_003046e0 0x3046E0, 1104 bytes */
void FUN_003046e0(int a, int b, float *pts, int n, float f, float z)
{
    float buf2[48];
    float buf[32];
    register int i;
    register int j;
    FUN_0019f3b0(fptodp(f), a, b);
    if (g_1d11500 != 0) {
        for (j = 0; j < n; j++) {
            buf2[j * 3] = pts[0] - g_cam.viewLeft;
            buf2[j * 3 + 1] = 480.0f - (pts[1] - g_cam.viewTop);
            buf2[j * 3 + 2] = z;
            pts += 2;
        }
        FUN_0019f410(buf2, n);
    } else {
        for (i = 0; i < n; i++) {
            buf[i * 2] = pts[0] - g_cam.viewLeft;
            buf[i * 2 + 1] = pts[1] - g_cam.viewTop;
            pts += 2;
        }
        FUN_0019f3c0(buf, fptodp(z), n);
    }
    FUN_0019f3d0();
}
