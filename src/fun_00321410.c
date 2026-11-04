#include "symbols.h"

extern void FUN_0018ea60(int);
extern void FUN_0012ed00(unsigned char *, int);
extern void FUN_00163150(int, int);

/* FUN_00321410 0x321410, 128 bytes */
int FUN_00321410(unsigned char *p, int a)
{
    int id;
    if (p[1] == 0xFF) {
        p[1] = 0;
    }
    id = p[1];
    FUN_0018ea60(id);
    FUN_0012ed00(p, a & 0xFF);
    FUN_00163150(id, 0);
    FUN_00163150(id, 1);
    return 0;
}
