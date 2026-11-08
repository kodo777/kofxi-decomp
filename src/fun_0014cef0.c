#include "symbols.h"
#include "slot.h"


/* FUN_0014cef0 0x14CEF0, 64 bytes */
int FUN_0014cef0(int a)
{
    if (g_slots[a & 0xff].f0 == 0) {
        return a;
    }
    a = 0xff;
    return a;
}
