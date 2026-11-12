/* NON-MATCHING best attempt: best 99.9%: only slti at,v1 vs slti v1,v1 (compare temp reg) differs; target keeps a separate andi v1,a0 copy for the >=0x15 test. Tried: switch for 0x12-0x14 (cases ascending), int t, casts */
#include "symbols.h"

extern unsigned char g_9bdaf8;
extern signed char g_9bda08;
extern unsigned short D_3C07B0[];
unsigned short FUN_0014ccb0(void);
unsigned char FUN_0018a130(int i);
unsigned char FUN_0018b5f0(int s);
void FUN_0014cb80(int id);

/* FUN_00311090 0x311090, 448 bytes */
void FUN_00311090(int arg)
{
    int i;
    unsigned short v;
    int s;
    unsigned char t;

    s = 0;
    v = FUN_0014ccb0();

    if (v == 0) {
        if ((g_9bdb10 & 3) == 3) {
            for (i = 0; i < 4; i++) {
                if (g_sides[i].b0a == 1 && (g_9bdaf8 & (1 << i))) {
                    s = i;
                    break;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (g_sides[i].b0a != 1) {
                    s = i;
                    break;
                }
            }
        }
        t = FUN_0018a130(s);
        switch (t) {
        case 0x12:
        case 0x13:
        case 0x14:
            t = FUN_0018b5f0(s);
            break;
        }
        if (t >= 0x15) {
            t = 0x12;
        }
        v = D_3C07B0[(unsigned char)t];
    }
    if (arg != 0) {
        if (g_9bda08 == 7) {
            slots_resetGlobals();
            FUN_0014cb80((unsigned char)v | 0x400);
        }
    } else if (g_9bda08 != 7) {
        slots_resetGlobals();
        FUN_0014cb80((unsigned char)v | 0x400);
    }
}
