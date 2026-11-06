/* NON-MATCHING best attempt: best 83.2%: switch(st) with local copy of g_challenge.step matches the branch layout; remaining diffs are load scheduling of g_1d4d918/g_challenge.w0c in case 1 and the shared-return layout (ours 12 bytes larger, uses bnezl delay-slot li instead of b/li). Tried if-chains, switch, single-exit return, split g_9bdb8c extern. */
#include "symbols.h"
#include "challenge.h"

extern char g_9bdb8c[];

/* FUN_003558b0 0x3558B0, 368 bytes */
int FUN_003558b0(void)
{
    unsigned char st = g_challenge.step;
    switch (st) {
    case 0:
        g_challenge.step = st + 1;
        break;
    case 1: {
        int off = g_9e9720 * 0x248;
        *(int *)((char *)g_9bdb8c + off) = 0xE0;
        *(int *)((char *)g_9bdb88 + off) = 0x230;
        if (*(unsigned *)(g_9bdb5c + off) & 0x10) {
            g_challenge.step = st + 1;
            g_challenge.w0c |= 0x4000;
            if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
                return 1;
            }
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 2;
        }
        break;
    }
    case 2:
        if (g_challenge.w0c == 0) {
            return 1;
        }
        if ((g_1d4d918 & 0x80) || (g_1d4d918 & 0x40000)) {
            return 1;
        }
        break;
    default:
        return 0;
    }
    return 0;
}
