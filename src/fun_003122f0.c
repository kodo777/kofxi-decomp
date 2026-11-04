#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

extern char g_3c08e0[];
extern char g_3c08f0[];
typedef struct { int a; char *b; int c; char *d; int e; } Args;
extern int FUN_002736d8(Args *p, int a, int b, int c, int d);

/* FUN_003122f0 0x3122F0, 112 bytes */
void FUN_003122f0(void)
{
    Args s;
    s.a = 1;
    s.d = g_3c08f0;
    s.e = 0x10000;
    s.b = g_3c08e0;
    s.c = 8;
    if (FUN_002736d8(&s, 0x23, 0, 0, 0) != 0) {
        ((Unal *)0)->v = 1;
    }
}
