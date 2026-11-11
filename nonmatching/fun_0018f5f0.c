/* NON-MATCHING best attempt: best 91.0%: switch case order must be ascending in source (tests emit reversed). Remaining diff only in case 0x20 load/store scheduling (target does lw/sw sequentially, ours hoists loads); volatile on src or dst globals did not help */
#include "symbols.h"

extern unsigned char g_9bced0;
extern int g_9bcee0;
extern int g_9bcee4;
extern int g_9bcee8;
extern int g_9bceec;
extern volatile int g_9bcef8;
extern volatile int g_9bcf04;
extern volatile int g_9bcf10;
extern volatile int g_9bcf1c;
extern char s_364290[];
extern char s_3642a0[];
extern char s_3642b0[];
extern int FUN_003036a0(void);
extern void FUN_003036d0(char *s);
extern void FUN_00197ff0(void);
extern void FUN_003221b0(int a, int b, char *c, char *d, char *e, int f, int g);

/* FUN_0018f5f0 0x18F5F0, 416 bytes */
int FUN_0018f5f0(void)
{
    int i;
    int *p;

    switch (g_9bced0) {
    case 0:
        p = &g_9bcee0;
        for (i = 0; i < 4; i++)
            *p++ = FUN_0032c8b0(5, i + 1);
        g_9bced0 = 0x20;
        break;
    case 0x20:
        g_9bcef8 = g_9bcee0;
        g_9bcf04 = g_9bcee4;
        g_9bcf10 = g_9bcee8;
        g_9bced0 = 0x21;
        g_9bcf1c = g_9bceec;
    case 0x21:
        FUN_003036d0(s_364290);
        g_9bced0 = 0x22;
        break;
    case 0x22:
        if (FUN_003036a0()) {
            FUN_0018f460();
            FUN_00197ff0();
            g_9bced0 = 0x30;
        }
        break;
    case 0x30:
        FUN_003221b0(FUN_0032c8b0(5, 0), 0, s_364290, s_3642a0, s_3642b0, 2, 0);
        FUN_0018f460();
        g_9bced0 = 0x40;
        break;
    case 0x40:
        return 1;
    }
    return 0;
}
