/* NON-MATCHING best attempt: best 99.2%: only diff is s_3d8700 arg (int param of FUN_0020e140): literal 0x3d8700 gives lui/ori, target lui/addiu inline; (int)&sym or (int)array cast gets hoisted out of loop into an s-reg (shifts all regs). Fixed: init order i,off,y,j; decl order off,y,j; increments off,y,j. Untried: pointer-typed prototype for FUN_0020e140 via function-pointer cast. */
#include "symbols.h"

/* FUN_0034c5d0 0x34C5D0, 384 bytes */
extern unsigned short g_1dfbe92;
extern char *g_3d4080;
extern char s_3d7ec0[], s_3d8940[], s_3d89e0[], s_3d8a30[], s_3d8a60[];
extern int s_3d8700;
extern void FUN_0020e370(int, int, int, char *, char *);
extern void FUN_0020de20(int, int, int, char *);
extern void FUN_0020dda0(int, int, char *);

void FUN_0034c5d0(void)
{
    int i;
    int off, y, j;
    int v = g_1dfbe92;
    FUN_0020a460();
    FUN_0020a660(5, 0);
    FUN_0020e310(s_3d7ec0, s_3d8940);
    FUN_0020e910(v, s_3d7ec0, s_3d89e0);
    FUN_0020e370(20, 0, 16, s_3d7ec0, s_3d8a30);
    i = 0;
    off = 0;
    y = 0x68;
    j = 0;
    for (; i < 20; i++) {
        char *p = g_3d4080 + off;
        if (*(int *)(p + 4) != 0) {
            FUN_0020de20(3, 0x40, y, p + 0x48);
            FUN_0020e140(*(int *)(g_3d4080 + off), 0x3d8700, (unsigned short *)s_3d8a60, 0, j);
            FUN_0020dda0(0xA0, y, g_3d4080 + off + 0x68);
            FUN_0020de20(5, 0x190, y, g_3d4080 + off + 0xA8);
            FUN_0020de20(5, 0x1F0, y, g_3d4080 + off + 0x88);
        }
        off += 0xC8;
        y += 16;
        j += 16;
    }
}
