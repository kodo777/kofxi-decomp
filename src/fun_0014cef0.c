#include "symbols.h"

typedef struct Slot {
    unsigned char f0;
    char pad0[0x4180 - 1];
} Slot;

extern Slot g_415dc0[14];

/* FUN_0014cef0 0x14CEF0, 64 bytes */
int FUN_0014cef0(int a)
{
    if (g_415dc0[a & 0xff].f0 == 0) {
        return a;
    }
    a = 0xff;
    return a;
}
