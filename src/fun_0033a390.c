#include "symbols.h"

extern unsigned char g_9e9740;

/* practice_optsChanged 0x33A390, 384 bytes */
int practice_optsChanged(void)
{
    if (g_9e9740 != 0) {
        return 1;
    }
    if (g_practiceSaved.o0 != g_practice.o0) {
        return 1;
    }
    if (g_practiceSaved.o1 != g_practice.o1) {
        return 1;
    }
    if (g_practiceSaved.o2 != g_practice.o2) {
        return 1;
    }
    if (g_practiceSaved.o3 != g_practice.o3) {
        return 1;
    }
    if (g_practiceSaved.o4 != g_practice.o4) {
        return 1;
    }
    if (g_practiceSaved.o5 != g_practice.o5) {
        return 1;
    }
    if (g_practiceSaved.o6 != g_practice.o6) {
        return 1;
    }
    if (g_practiceSaved.o7 != g_practice.o7) {
        return 1;
    }
    if (g_practiceSaved.o8 != g_practice.o8) {
        return 1;
    }
    if (g_practiceSaved.o9 != g_practice.o9) {
        return 1;
    }
    return g_practiceSaved.oA != g_practice.oA;
}
