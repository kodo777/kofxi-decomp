#include "symbols.h"
#include "actor.h"

extern int actor_getSide(int);
extern int side_countRemainingMembers(unsigned char side);
extern int math_compareOp(int a, int b, int op);
extern int FUN_00143850(char *p, unsigned short v);

/* FUN_00147b20 0x147B20, 128 bytes */
int FUN_00147b20(unsigned short *a, char *b)
{
    unsigned short v;
    int s = side_countRemainingMembers(actor_getSide(((Actor *)b)->id) & 0xff);
    v = a[0];
    if ((unsigned short)math_compareOp(s, a[1], a[2])) {
        FUN_00143850(b, v);
    }
    return 3;
}
