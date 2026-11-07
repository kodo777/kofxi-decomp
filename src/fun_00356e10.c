#include "symbols.h"

extern unsigned char g_1dfbed2;
extern int g_1dfbee4;
extern int g_1dfbee8;

typedef struct Obj49C {
    char pad[0x28C];
    short arr[0x108];
    unsigned int f49c;
} Obj49C;

extern Obj49C *FUN_0018a040(int a, int b, int c, int d);
extern void FUN_00354160(void);
extern void array_setS16(short *arr, int idx, short val);

/* FUN_00356e10 0x356E10, 176 bytes */
Obj49C *FUN_00356e10(void)
{
    Obj49C *p;
    int t;
    int a = 0x2000000;
    int b = 0x20000;
    switch (g_1dfbed2) {
    case 0:
        g_1dfbed2 = g_1dfbed2 + 1;
        break;
    case 1:
        g_1dfbee8 = 5;
        t = g_1dfbee4 | 0x80;
        g_1dfbee4 = t | b;
        g_1dfbee4 |= a;
        p = FUN_0018a040(g_9e9720, a, b, t);
        if (p == 0) {
            return 0;
        }
        p->f49c |= 0x80;
        array_setS16(p->arr, 0, 0x28);
    default:
        break;
    }
    FUN_00354160();
}
