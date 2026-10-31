#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

/* FUN_00312c20 0x312C20, 144 bytes */
int FUN_00312c20(int a)
{
    if (a == 256) return 8;
    if (a == 128) return 7;
    if (a == 512) return 9;
    if (a == 64) return 6;
    if (a == 32) return 5;
    if (a == 16) return 4;
    if (a == 8) return 2;
    ((Unal *)0)->v = 1;
}
