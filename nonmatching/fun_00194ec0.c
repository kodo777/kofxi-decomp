/* NON-MATCHING best attempt: best 99.4%: only slti dest at vs v0 differs (same as 0x194e70); tried nested if, int b, local temp, &0xff form (worse) */
#include "symbols.h"
extern char *g_9bd148;

int FUN_00194ec0(int a, unsigned char b)
{
    if ((unsigned char)(b - 15) >= 13) {
        if (!(((unsigned char *)g_9bd148)[0x8c] & 0x8))
            return 0;
    }
    return -1;
}
