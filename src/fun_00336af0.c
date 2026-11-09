#include "symbols.h"

extern void FUN_0014e3f0(int, int);

/* FUN_00336af0 0x336AF0, 288 bytes */
int FUN_00336af0(unsigned short a, char b)
{
    if (b & 1) {
        if (g_9bea22 & a) {
            if (a & 0x2000) {
                FUN_0014e3f0(0x126, 0);
            } else if (a & 0x4000) {
                FUN_0014e3f0(0x13e, 0);
            } else if (a & 0xf0) {
                FUN_0014e3f0(0x125, 0);
            }
            return 1;
        }
    }
    if (b & 2) {
        if (g_9bea2e & a) {
            if (a & 0x2000) {
                FUN_0014e3f0(0x126, 0);
            } else if (a & 0x4000) {
                FUN_0014e3f0(0x13e, 0);
            } else if (a & 0xf0) {
                FUN_0014e3f0(0x125, 0);
            }
            return 1;
        }
    }
    return 0;
}
