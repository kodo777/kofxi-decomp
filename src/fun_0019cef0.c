#include "symbols.h"

void FUN_0019cef0(char *a, unsigned short idx) {
    char *p = (char *)(idx * 8) + (int)a;
    short *q = (short *)(p + 0x104);
    *(short *)(p + 0x100) = 0x243;
    *q = 0x12C;
    if (g_settings.opt0 == 0) {
        *q = 0x258;
    }
    *(unsigned char *)(a + 0xF7) = 1;
    *(int *)(a + 0x498) |= 0x40;
}
