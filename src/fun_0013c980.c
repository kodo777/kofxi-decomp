#include "symbols.h"

extern int FUN_0013e200(int p);
extern int FUN_0013e340(void *a, int b, int c, int d);
extern unsigned char g_3dc970[];
extern unsigned char s_3dc770[];
extern unsigned char g_3dca70[];

#define CLR do { *(int *)(a + 0x23c) &= ~0x10; *(int *)(a + 0x23c) &= ~0x20; *(int *)(a + 0x23c) |= 0x2000; return 0; } while (0)

/* com_chooseGuardResponse 0x13C980, 480 bytes */
/* desc: Rolls and picks a weighted response type to an incoming attack, rejecting choices unsuited to that attack's class. */
int com_chooseGuardResponse(char *a, char *b)
{
    int r;
    int c, d, e;
    if (FUN_0013e200(7) == 0) {
        if (!(*(int *)(a + 0x23c) & 0x2000)) {
            return 0;
        }
    }
    r = FUN_0013e280(4, 3);
    *(int *)(a + 0x23c) |= 0x20;
    *(short *)(a + 0x246) = 500;
    c = g_3dc970[(unsigned char)b[0x204]];
    d = s_3dc770[(unsigned char)b[0x204]];
    e = g_3dca70[(unsigned char)b[0x204]];
    switch (r) {
    case 0:
        if (e == 5) CLR;
        *(short *)(a + 0x240) = 0;
        break;
    case 1:
        if (c == 4 || e == 2 || e == 9) CLR;
        *(short *)(a + 0x240) = 1;
        break;
    case 2:
        if (c == 4 || c == 3 || e == 4 || d == 1 || (e - 8) < 2u) CLR;
        *(int *)(a + 0x23c) &= ~0x40;
        *(short *)(a + 0x240) = FUN_0013e340(b, e, d, c) + 2;
        break;
    }
    *(int *)(a + 0x23c) &= ~0x2000;
    return 1;
}
