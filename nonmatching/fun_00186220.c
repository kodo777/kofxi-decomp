/* NON-MATCHING best attempt: best 94.1%: if-chain 0x51 / (0x9f || flag 0x10000000) / 0 / 5 / else fixes the branch layout (was 81.6% with switch); one pointer var reused for arg->0x10 and the side ptr. Left: notDone gets s3 and the s3 ptr gets s1 (target opposite); int notDone 93.7% (addiu not daddiu, keep uchar); moving notDone=1 after the calls 68.4%. Untried in isolation: 'mask &=; notDone=0; f6=8' order in the else branches (it fixed the first else block's li 8 placement) */
#include "symbols.h"
#include "scene.h"

extern void FUN_0016abf0(void *p);
extern void FUN_00186e70(void *p);
extern void FUN_00185fb0(void *p);
extern int FUN_0018b070(void *p);
extern char *FUN_00189ec0(int a);

/* FUN_00186220 0x186220, 560 bytes */
void FUN_00186220(void *arg0)
{
    char *p;
    unsigned char notDone;
    char *s2;
    char *s3;
    unsigned short st;
    short r;
    int f;

    notDone = 1;
    p = *(char **)((char *)arg0 + 0x10);
    s2 = *(char **)((char *)FUN_00189f20(*(int *)(p + 0xdc)) + 0x10);
    s3 = FUN_00189ec0(*(int *)(s2 + 0xdc));
    p = *(char **)(*(char **)((char *)&g_sides[0].w64[0] + ((*(unsigned *)(p + 0xdc) & 0xc) >> 2) * 0x248) + 0x10);
    FUN_00186e70(s2);
    st = *(unsigned short *)(s2 + 0xec);
    if (st == 0x51) {
        *(char *)(s2 + 0xf6) = 8;
    } else if (st == 0x9f || (*(int *)(s2 + 0x498) & 0x10000000)) {
        if (p == s2) {
            *(char *)(s2 + 0xf6) = 2;
            *(short *)(s2 + 0xf0) = 0;
            FUN_0016abf0(s2);
            notDone = 0;
            *(int *)(s2 + 0x498) &= 0xefffffff;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        } else {
            notDone = 0;
            *(int *)(s2 + 0x498) &= 0xefffffff;
            *(char *)(s2 + 0xf6) = 8;
        }
    } else if (st == 0) {
        if (p == s2) {
            *(char *)(s2 + 0xf6) = 2;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        } else {
            notDone = 0;
            *(int *)(s2 + 0x498) &= 0xefffffff;
            *(char *)(s2 + 0xf6) = 8;
        }
    } else if (st == 5) {
        if (p == s2) {
            *(char *)(s2 + 0xf6) = 2;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        } else {
            notDone = 0;
            *(int *)(s2 + 0x498) &= 0xefffffff;
            *(char *)(s2 + 0xf6) = 8;
        }
    } else {
        f = *(int *)(s2 + 0x494);
        if (f & 1) {
            *(char *)(s2 + 0xf6) = 2;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        } else if (f & 0x200) {
            *(char *)(s2 + 0xf6) = 2;
            *(unsigned char *)(s3 + 0x16) &= 0xfc;
        }
    }
    if (notDone) {
        r = FUN_0018b070(s2);
        if (r != -1) {
            *(short *)(s2 + 0xf0) = r;
            FUN_0016abf0(s2);
        }
    }
    FUN_00185fb0(s2);
}
