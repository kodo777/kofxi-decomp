#include "symbols.h"

extern void FUN_00322030(void);
extern void FUN_00322b60(void);
extern void FUN_0017e850(void);
extern void FUN_0017dba0(void);
extern void FUN_00197ff0(void);
extern void FUN_00150940(void);
extern void FUN_003206c0(void);
extern int FUN_00311250(unsigned short idx);
extern void side_resetByMode(void);
extern void FUN_00153830(void);
extern void FUN_0014b510(int);
extern void FUN_0014b190(void);
extern void FUN_0032d170(void);
extern void FUN_0018f790(void);
extern void FUN_0018d6c0(void);
extern int FUN_0012edd0(void);
extern void FUN_0018d640(void);
extern int FUN_003211f0(unsigned char *p);
extern void FUN_001a58d0(void);
extern short g_1dcf370;
extern unsigned char g_9bced0;
extern unsigned char g_1dc03e8;
extern int g_1dc0388;
extern unsigned char g_9bd9a0;
extern int g_1dc03a0[6];
extern void *g_1dc03c0[6];

/* FUN_00320d60 0x320D60, 400 bytes */
int FUN_00320d60(void)
{
    int i, j, base;
    Side *s;

    FUN_00322030();
    FUN_00322b60();
    FUN_0017e850();
    FUN_0017dba0();
    FUN_0015c2f0();
    FUN_00197ff0();
    charRes_resetAll();
    FUN_00150940();
    FUN_003206c0();
    g_1dcf370 = 0;
    g_9bced0 = 0;
    g_1dc03e8 = 0;
    g_9bd9a0 = 0;
    g_1dc0388 = 1;
    slots_releaseAll();
    for (i = 0, base = 0, s = g_sides; i < 2; i++, base += 3, s = (Side *)((char *)s + 0x248)) {
        unsigned char *p;
        for (j = 0, p = (unsigned char *)s; j < 3; j++, p += 0x20) {
            int k = j + base;
            g_1dc03a0[k] = k;
            g_1dc03c0[k] = p + 0x14c;
            FUN_00311250(p[0x14d]);
        }
    }
    side_resetByMode();
    FUN_00153830();
    FUN_0014b510(g_stageId);
    FUN_0014b190();
    FUN_0032d170();
    FUN_0018f790();
    FUN_0018d6c0();
    FUN_0012edd0();
    FUN_0018d640();
    FUN_003211f0(&g_1dc03e8);
    g_1dc0388 = 0;
    FUN_001a58d0();
    return 1;
}
