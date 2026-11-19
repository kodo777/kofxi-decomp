/* NON-MATCHING best attempt: best 99.3%: only regalloc in the else (buf) loop; target is ours shifted up ~2 regs (i a3, limit a2, ptr t0, rem ptr a2) as if two values held a0/a1 across the else loops. Retry tried: P2/P3 struct types with one shared i (i a1), single i=0 before the if (worse, i in v0), float *d=buf for the call (d went to s-reg, worse), else loop as static inline conv2(d,s,n) and conv2(s,n,d) (i a2, limit a0, ptr a1). Permuter base 185, no gain. */
#include "symbols.h"
#include "camera.h"

extern unsigned char g_1d11500;
extern long fptodp(float f);
extern void FUN_0019f3b0(long d, int a, int b);
extern void FUN_0019f3d0(void);
extern void FUN_0019f410(float *p, int n);
extern void FUN_0019f3c0(float *p, long d, int n);

/* FUN_003046e0 0x3046E0, 1104 bytes */
typedef struct P2 { float x, y; } P2;
typedef struct P3 { float x, y, z; } P3;

static inline void conv2(P2 *s, int n, P2 *d)
{
    int i;
    for (i = 0; i < n; i++) {
        d[i].x = s->x - g_cam.viewLeft;
        d[i].y = s->y - g_cam.viewTop;
        s++;
    }
}

void FUN_003046e0(int a, int b, P2 *pts, int n, float f, float z)
{
    int i;
    P3 buf2[16];
    P2 buf[16];
    FUN_0019f3b0(fptodp(f), a, b);
    if (g_1d11500 != 0) {
        for (i = 0; i < n; i++) {
            buf2[i].x = pts->x - g_cam.viewLeft;
            buf2[i].y = 480.0f - (pts->y - g_cam.viewTop);
            buf2[i].z = z;
            pts++;
        }
        FUN_0019f410((float *)buf2, n);
    } else {
        conv2(pts, n, buf);
        FUN_0019f3c0((float *)buf, fptodp(z), n);
    }
    FUN_0019f3d0();
}
