/* NON-MATCHING best attempt: best 84.2%: base = (char)flag==0?320:384 before a while((c=*s)!=0) loop gives target branch shape (was 82.3%); remaining diff: target hoists y-16 into s0 (5 saved regs), ours recomputes a1=y-16 in loop (4 regs). Tried yy temp, do-while, if/else base, int/char c; register-only, permuter candidate */
/* NON-MATCHING best attempt: best 84.2%: base hoisted before a while loop with char c fixes the branch shape (was 82.3%).
   Remaining: target hoists y-16 into s0 (5 saved regs, x s4,y s3,s s2,base s1); ours recomputes y-16 in the loop (4 regs).
   Earlier tries: int/char c, yy temp, do-while, inline base, if/else vs ternary base. */
#include "symbols.h"

extern int FUN_0012a0f8(char *);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_003397f0 0x3397F0, 320 bytes */
void FUN_003397f0(int x, int y, char *s, int flag)
{
    int len;
    int base;
    char c;
    len = FUN_0012a0f8(s);
    x -= (len / 2) * 16;
    if (len % 2 != 0) {
        x -= 8;
    }
    base = (char)flag == 0 ? 320 : 384;
    while ((c = *s) != 0) {
        FUN_00302ea0(x, y - 16, -1, 16, 16, ((c - 32) % 16) * 16, base + ((c - 32) / 16) * 16, 16, 16, 255, 0, 1);
        s++;
        x += 16;
    }
}
