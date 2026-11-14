/* NON-MATCHING best attempt: best 98.3%: ours caches g_9baf68 in s0 across FUN_00163df0 call (target reloads: lw v0; call; lui/lw v1 compare), so s0/s3 vs s1 allocation shifts; tried volatile cast, operand swap, plain int locals */
#include "symbols.h"

extern unsigned g_9ba7d8;
extern char g_9ba788;
extern int g_9ba7a8;
extern int g_9ba780;
extern char g_9bad78[];
extern int g_9bace0;
extern int g_9ba790;
extern short g_9bad70;
extern signed char g_3dd830[];
extern short g_3637d8;
extern short g_3637e0;
extern short g_3637e8;
#define P68 ((int *) g_9baf68)
extern void FUN_001986b0(void);
extern void FUN_0019f540(void);
extern void FUN_00163d70(void);
extern void FUN_00163e00(void);
extern int FUN_00163df0(void);
extern signed char FUN_00163de0(void);
extern int FUN_00178040(unsigned int);
extern void FUN_00178090(unsigned short);
extern void FUN_001769b0(void *);
extern void FUN_0019acb0(void);
extern void FUN_001a57f0(void *);
extern void pool_freeBlockCoalesce(void *);
extern char FUN_00176a80(int);
extern char FUN_00176a20(int);
extern void FUN_0018f2b0(int);

/* FUN_00178170 0x178170, 736 bytes */
void FUN_00178170(int *arg)
{
    unsigned char *st = (unsigned char *) arg[4];
    unsigned lim = g_9ba7d8;
    int a, b;

    switch (st[4]) {
    case 1:
        FUN_001986b0();
        FUN_0019f540();
        if (g_9ba788) FUN_00163d80(&g_9bace0);
        if (g_3dd830[g_9bad70]) FUN_00163d80(&g_9ba790);
        st[4] = 2;
        g_9bace8 = 2;
        if (FUN_00178040(lim)) return;
    case 2:
        FUN_001769b0(&g_9ba7a8);
        if (P68) {
            if (FUN_00163df0() == (int) P68 && FUN_00163de0() != 1) {
                FUN_00163e00();
                FUN_001769b0(&g_9baf68);
                break;
            }
            if (P68[5]) {
                FUN_0019acb0();
                g_9bd514 = 0;
            }
            *(unsigned short *) st = ((unsigned short *) P68)[2];
            FUN_001769b0(&g_9ba7b0);
            FUN_001769b0(&g_9baf68);
            st[4] = 3;
            g_9bace8 = 3;
            if (FUN_00178040(lim)) return;
    case 3:
            a = *(unsigned short *) st;
            for (b = *(unsigned short *) (st + 2); b < a; b++) {
                FUN_00178090(b);
                if (FUN_00178040(lim)) {
                    *(unsigned short *) (st + 2) = b + 1;
                    return;
                }
            }
            st[4] = 4;
            g_9bace8 = 4;
        }
    }
    if (g_9ba780) {
        FUN_001a57f0(g_9bad78);
        pool_freeBlockCoalesce((void *) g_9ba780);
        g_9ba780 = 0;
    }
    if (FUN_00176a80(*(unsigned char *) &g_9bad70)) {
        g_9bd514 = 0;
        FUN_0019acb0();
    }
    if (FUN_00176a20(*(unsigned char *) &g_9bad70))FUN_0018f2b0(3);
    g_3637d8 = -1;
    g_9ba788 = 0;
    g_3637e0 = -1;
    g_9bace0 = 0;
    g_3637e8 = -1;
    st[4] = 5;
    g_9bace8 = 5;
    FUN_00155ca0(arg, 5);
    FUN_00163d70();
}
