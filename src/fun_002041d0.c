#include "symbols.h"
#include "menuctx.h"

#define B(o) (*((unsigned char *)g_menuCtx + (o)))

/* FUN_002041d0 0x2041D0, 624 bytes */
void FUN_002041d0(int mode)
{
    volatile unsigned char u[16];
    unsigned char a, b;

    switch (mode) {
    case 0:
        FUN_001272d8((char *)g_menuCtx + 0x4F1, 0, 8);
        B(0x4F0) = 0;
        B(0x4F1) = 1;
        B(0x4F2) = 2;
        B(0x4F8) = 10;
        B(0x4F6) = u[12];
        break;
    case 1:
        a = B(0x4F5);
        b = B(0x4F6);
        FUN_001272d8((char *)g_menuCtx + 0x4F1, 0, 8);
        B(0x4F1) = 1;
        B(0x4F2) = 2;
        B(0x4F3) = 4;
        B(0x4F4) = 3;
        B(0x4F5) = (B(0x4F0) == 3) ? a : 5;
        B(0x4F6) = (B(0x4F0) == 3) ? b : 6;
        B(0x4F7) = g_menuCtx->f18 ? 11 : 9;
        B(0x4F8) = 10;
        B(0x4F0) = 1;
        break;
    case 2:
        FUN_001272d8((char *)g_menuCtx + 0x4F1, 0, 8);
        B(0x4F0) = 2;
        B(0x4F1) = 1;
        B(0x4F2) = 2;
        B(0x4F8) = 10;
        B(0x4F5) = 8;
        break;
    case 3:
        a = B(0x4F5);
        b = B(0x4F6);
        FUN_001272d8((char *)g_menuCtx + 0x4F1, 0, 8);
        B(0x4F0) = 3;
        B(0x4F3) = 4;
        B(0x4F4) = 3;
        B(0x4F5) = a;
        B(0x4F6) = b;
        break;
    }
}
