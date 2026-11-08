#include "symbols.h"
#include "menuctx.h"

extern void FUN_00204440(void);
extern void FUN_00204480(int a0, int a1, char *a2);
extern void FUN_00204b00(int a0, int a1, int a2, char *a3);
extern void FUN_00204b10(int a0, int a1, int a2);
extern void FUN_00204be0(int a0, int a1);

#define B(o) (*((unsigned char *)g_menuCtx + (o)))

/* FUN_002066a0 0x2066A0, 272 bytes */
void FUN_002066a0(void)
{
    if (B(0x4F0) == 0) {
        switch (B(0x62)) {
        case 4:
            if (B(0x61) != 0) {
                if (B(0x63) != 0) {
                    FUN_00204480(0x160, 0x174, s_399f14);
                } else {
                    FUN_00204480(0x160, 0x174, s_399f20);
                }
            }
            FUN_00204480(0x1E0, 0x174, s_399ea8);
            break;
        default:
            FUN_00204480(0x140, B(0x62) * 16 + 0x130, s_39a028);
            FUN_00204b00(0x1E0, 0x174, 0x40, s_399e90);
            break;
        }
        FUN_00204440();
        if (B(0x62) == 0) {
            FUN_00204be0(0x1F0, 0x130);
        } else {
            FUN_00204b10(0x1F0, 0x130, 0x80);
        }
    }
}
