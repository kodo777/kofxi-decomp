#include "symbols.h"

extern int FUN_00143850(char *p, unsigned short v);
extern int math_compareOp(int a, int b, int op);

/* fun_00148470 0x148470, 96 bytes */
int FUN_00148470(unsigned short *p, char *b)
{
    unsigned short v = p[0];
    if ((unsigned short)math_compareOp(g_9bda60, p[1], p[2])) {
        FUN_00143850(b, v);
    }
    return 3;
}
