/* NON-MATCHING best attempt: best 81.6%: register assignment (notDone/s2/s3 swapped; decl order doesn't control) and switch case order (0x9f tested before 0x51, +12 bytes); tried if-chain and nested switch with goto-into-case */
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
    char *s0;
    char *s2;
    unsigned char notDone = 1;
    char *s3;
    unsigned idx;
    unsigned short st;
    short r;
    int f;

    s0 = *(char **)((char *)arg0 + 0x10);
    s2 = *(char **)((char *)FUN_00189f20(*(int *)(s0 + 0xdc)) + 0x10);
    s3 = FUN_00189ec0(*(int *)(s2 + 0xdc));
    idx = (*(unsigned *)(s0 + 0xdc) & 0xc) >> 2;
    s0 = *(char **)(*(char **)((char *)&g_sides[0].w64[0] + idx * 0x248) + 0x10);
    FUN_00186e70(s2);
    st = *(unsigned short *)(s2 + 0xec);
    switch (st) {
    case 0x51:
        *(char *)(s2 + 0xf6) = 8;
        break;
    default:
        if (*(int *)(s2 + 0x498) & 0x10000000) {
    case 0x9f:
            if (s0 == s2) {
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
        } else {
            switch (st) {
            case 0:
                if (s0 == s2) {
                    *(char *)(s2 + 0xf6) = 2;
                    *(unsigned char *)(s3 + 0x16) &= 0xfc;
                } else {
                    notDone = 0;
                    *(int *)(s2 + 0x498) &= 0xefffffff;
                    *(char *)(s2 + 0xf6) = 8;
                }
                break;
            case 5:
                if (s0 == s2) {
                    *(char *)(s2 + 0xf6) = 2;
                    *(unsigned char *)(s3 + 0x16) &= 0xfc;
                } else {
                    notDone = 0;
                    *(int *)(s2 + 0x498) &= 0xefffffff;
                    *(char *)(s2 + 0xf6) = 8;
                }
                break;
            default:
                f = *(int *)(s2 + 0x494);
                if (f & 1) {
                    *(char *)(s2 + 0xf6) = 2;
                    *(unsigned char *)(s3 + 0x16) &= 0xfc;
                } else if (f & 0x200) {
                    *(char *)(s2 + 0xf6) = 2;
                    *(unsigned char *)(s3 + 0x16) &= 0xfc;
                }
                break;
            }
        }
        break;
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
