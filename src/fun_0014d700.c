#include "symbols.h"
#include "port.h"
#include "slot.h"

extern void FUN_001b9d68(int, int, int);

/* FUN_0014d700 0x14D700, 208 bytes */
/* Declared float but returns nothing (the original leaves f0 as it is; no caller reads it): CodeWarrior allocates
   registers differently for a void function, so the type stays. A port may make it void. */
float FUN_0014d700(unsigned char idx, float f)
{
    int v;
    Slot *s;

    if (g_settings.flags & 0x10) {
        v = -15.0f * f;
        if (v > 15) {
            v = 15;
        } else if (v < -15) {
            v = -15;
        }
        if (v != g_slots[idx].f4150) {
            FUN_001b9d68(g_slots[idx].f4, 0, v);
            g_slots[idx].f4150 = v;
        }
    }
    /* port: no value on the PS2 (f0 as left); the only caller, FUN_0014c760, discards it */
    PORT_RETURN(0.0f)
}
