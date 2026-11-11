/* NON-MATCHING best attempt: best 96.0%: only s-reg assignment (i=s3/off=s0 in target vs swapped) and placement of p/off init moves after blez differ; tried decl order, init order, h via char* global, i=0 hoisted */
#include "symbols.h"

extern char g_1dedddc0[];
struct Hdr { int n; int cnt; };
extern int g_1de4368;
extern char *g_3d4088;
void FUN_0034f560(void);
void FUN_0034f5e0(void);
extern void clearBuf_1de4380(void);
extern void FUN_0020d6c0(void *, void *);
extern int FUN_0034a4e0(void *);
extern void FUN_002099d0(void *);
void FUN_0034f360(void);

/* FUN_0034f3d0 0x34F3D0, 400 bytes */
void FUN_0034f3d0(void)
{
    int i;
    struct Hdr *h = (struct Hdr *)g_1dedddc0;
    char *p;
    int off;
    unsigned int t;

    clearBuf_1de4380();
    g_1de4368 = h->n / 20;
    if (h->cnt != 0) {
        p = (char *)h;
        for (off = 0, i = 0; i < h->cnt; i++, p += 0xd8, off += 0x4c) {
            FUN_0020d6c0(g_3d4088 + off, p + 0xc);
            t = *(unsigned int *)(p + 0x98);
            *(char *)(g_3d4088 + off + 0x40) = *(int *)(p + 0x38);
            *(char *)(g_3d4088 + off + 0x43) = t >> 16;
            *(char *)(g_3d4088 + off + 0x44) = t;
            *(int *)(g_3d4088 + off + 0x48) = *(int *)(p + 8);
            *(char *)(g_3d4088 + off + 0x42) = FUN_0034a4e0(g_3d4088 + off);
            if (g_3d40b0 == *(int *)(g_3d4088 + off + 0x48)) {
                FUN_002099d0(FUN_0034f560);
                return;
            }
        }
    }
    if (g_1de4370 == g_1de4368) {
        FUN_002099d0(FUN_0034f5e0);
    } else {
        g_1de4370++;
        FUN_002099d0(FUN_0034f360);
    }
}
