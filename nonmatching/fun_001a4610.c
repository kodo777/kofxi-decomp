/* NON-MATCHING best attempt: best 77.0%: chained global-int arithmetic (g=(int)prev+C) gives right structure but CW puts constants in v1/a0 instead of at (target addu a0,v1,at) and switch dispatch order differs (target tests 1,2,0 with store of a0 before; ours 1 test later); local pointer chain constant-folds to base+off (76%); case-1-first switch 0.1%. Untried: pointer-typed globals, if/else dispatch */
/* symbols.h declares these with other types; this attempt keeps its own (scripts/nmref.sh: SAME) */
#define g_1c0a478 g_1c0a478_symbols_h
#define g_1c0a468 g_1c0a468_symbols_h
#include "symbols.h"
#undef g_1c0a478
#undef g_1c0a468
extern int g_1c0a478;
extern int g_1c0a468;
#include "menuctx.h"

extern int g_36e100;
extern char g_125f080[];
extern char *g_9eb7e8;
extern char *g_9eb7c0;
extern char *g_9eb7e0;
extern char *g_9eb7f0;
extern void FUN_002fd030(void);
extern void FUN_001a45a0(void);

/* FUN_001a4610 0x1A4610, 304 bytes */
void FUN_001a4610(int mode)
{
    char *p;
    g_36e100 = mode;
    switch (mode) {
    case 2:
    case 0:
        p = g_125f080;
        g_9eb7e8 = p;
        p += 0x300000;
        g_9eb7d8 = p;
        p += 0x200000;
        g_1c0a478 = (int)p;
        p += 0x80000;
        g_1c0a468 = (int)p;
        p += 0x80000;
        g_1c0a488 = (__int128 *)p;
        p += 0x100000;
        g_1c0a490 = (int)p;
        p += 0x100000;
        g_9eb7c0 = p;
        FUN_002fd030();
        break;
    case 1:
        p = g_125f080;
        g_1c0a490 = (int)p;
        p += 0xA0200;
        g_1c0a488 = (__int128 *)p;
        p += 0xA0200;
        g_menuCtx = (MenuCtx *)p;
        p += 0x10000;
        g_9eb7f0 = p;
        p += 0x300000;
        g_9eb7e0 = p;
        FUN_001a45a0();
        FUN_001272d8(g_menuCtx, 0, 0xE30);
        break;
    }
}
