/* NON-MATCHING best attempt: best 76.4%: range-check branch is beqz+nop+b (target bnezl with li -1 in delay slot) and last test beqzl vs bnez/nop/b/move; tried early returns, nested if, r-variable chain, ternary chain, && */
#include "symbols.h"

extern int g_9bd170;
extern unsigned char g_9bd078;

/* FUN_00195ee0 0x195EE0, 96 bytes */
int FUN_00195ee0(int a0, int a1)
{
    int r;
    if (g_9bd170 & 0xC00) {
        r = -1;
    } else if ((int)(unsigned char)((a1 & 0xFF) - 0xF) < 0xE) {
        r = -1;
    } else {
        if (g_9bd078 & 4) {
            r = -1;
        } else {
            r = 0;
        }
    }
    return r;
}
