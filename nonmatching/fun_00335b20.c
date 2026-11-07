/* NON-MATCHING best attempt: best 97.1%: target recomputes (c-32) before the /16 (extra addiu v1,a1,-32) and swaps temp regs for the 16/3 stack args; ours CSEs the subtract. Tried: pointer vs index loop, hoisted y-16, separate locals a/b, u/v locals, char local */
#include "symbols.h"

extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00335b20 0x335B20, 208 bytes */
void FUN_00335b20(int x, int y, char *s)
{
    int i;
    int yy = y - 16;
    for (i = 0; i < 3; i++) {
        char c = *s;
        FUN_00302ea0(x, yy, -22477, 16, 16, ((c - 32) % 16) * 16, ((c - 32) / 16) * 16 + 320, 16, 16, 255, 0, 3);
        s++;
        x += 16;
    }
}
