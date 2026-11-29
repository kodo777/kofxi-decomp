#include "symbols.h"
extern int FUN_00153260(int a, char *b, int c);

extern int obj_scriptRequest(char *obj, unsigned short v);

/* obj_scriptOpJumpIfLanded 0x32AE70, 96 bytes */
/* desc: Script opcode that switches script when the object has negative Y velocity and the position table test at its X passes. */
int obj_scriptOpJumpIfLanded(unsigned short *a, char *b)
{
    unsigned short v = a[0];
    unsigned short x = a[1];
    unsigned short y = a[2];
    if (*(int *)(b + 20) < 0) {
        if (FUN_00153260(x, b, y)) {
            obj_scriptRequest(b, v);
        }
    }
    return 3;
}
