/* NON-MATCHING best attempt: best 99.3%: only r register differs (target v0 for mfhi/index/compare, ours a2); tried do/while+ptr, while(g[r=..]), for(;;) break, if/else-return, switch (worse), separate g_1dde84e symbol */
#include "symbols.h"

extern int FUN_00128ef8(void);
extern unsigned char g_1dde84e;

/* FUN_0033de90 0x33DE90, 128 bytes */
void FUN_0033de90(void)
{
    int r;
    while (g_1dde830[r = FUN_00128ef8() % 48] == 0xFF)
        ;
    g_1dde830[r] = 0xFF;
    if (r == 30 || r == 47) {
        g_1dde84e = 0xFF;
        g_1dde85f = 0xFF;
    }
}
