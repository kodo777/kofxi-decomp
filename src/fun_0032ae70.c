#include "symbols.h"
extern int FUN_00153260(int a, char *b, int c);

extern int obj_scriptRequest(char *obj, unsigned short v);

/* FUN_0032ae70 0x32AE70, 96 bytes */
int FUN_0032ae70(unsigned short *a, char *b)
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
