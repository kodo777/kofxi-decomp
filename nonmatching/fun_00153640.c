/* NON-MATCHING best attempt: best ~92%: 24-bit offset field kept as 64-bit dsrl32 result in target (addu s2,a0 directly), ours adds dsll32/dsra32 sext + s1/s2 swap (base/e regs) and a4 vs t0 for 5th arg; tried bitfields, ull/long long/int off, int base */
#include "symbols.h"

void FUN_003225e0();

extern int g_92ef58;

/* FUN_00153640 0x153640, 400 bytes */
int FUN_00153640(void)
{
    char buf[32];
    unsigned int n, i;
    unsigned int *e;
    int w;
    unsigned int off;
    unsigned char t;
    char *base;

    FUN_001297c8(buf, (char *)0x3dd118, g_stageId);
    g_92ef58 = heap_allocFirstFit64(0x380000);
    FUN_001a40d0(buf, g_92ef58, 0x380000);
    FUN_0032c890(4, g_92ef58);
    g_92ef70 = FUN_0032c8b0(4, 0);
    g_92ef68 = FUN_0032c8b0(4, 1);
    if (g_stageId == 4) {
        g_92ef60 = FUN_0032c8b0(4, 2);
    } else {
        g_92ef60 = 0;
    }
    base = (char *)g_92ef70;
    n = *(unsigned int *)base;
    e = (unsigned int *)base;
    for (i = 0; i < n; i++, e++) {
        w = e[1];
        t = (unsigned int)w >> 24;
        off = (unsigned long long)((long long)w << 40) >> 40;
        switch (t) {
        case 0: g_92ef88 = base + off; break;
        case 1: g_92ef80 = base + off; break;
        case 2: g_92ef78 = (unsigned short *)(base + off); break;
        case 3: FUN_003225e0(base, 3, s_35e7b8, 1, 256); break;
        }
    }
    return 1;
}
