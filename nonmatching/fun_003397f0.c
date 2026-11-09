/* NON-MATCHING best attempt: best 82.3%: target uses 5 saved regs (x s4,y s3,s s2,base s1,s0=flag then reused for hoisted y-16); ours coalesces to 4 regs (base overwrites flag reg). Tried int/char c, yy temp, do-while, inline base; none give the extra reg */
#include "symbols.h"

extern int FUN_0012a0f8(char *);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_003397f0 0x3397F0, 320 bytes */
void FUN_003397f0(int x, int y, char *s, int flag)
{
    int len;
    char ch;
    len = FUN_0012a0f8(s);
    x -= (len / 2) * 16;
    if (len % 2 != 0) {
        x -= 8;
    }
    ch = *s;
    if (ch != 0) {
        do {
            FUN_00302ea0(x, y - 16, -1, 16, 16, ((ch - 32) % 16) * 16, ((char)flag == 0 ? 320 : 384) + ((ch - 32) / 16) * 16, 16, 16, 255, 0, 1);
            s++;
            ch = *s;
            x += 16;
        } while (ch != 0);
    }
}
