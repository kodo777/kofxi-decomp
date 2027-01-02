#include "symbols.h"

/* a2 is the va_list of the effect command's arguments (8-byte slots) */
#define VA_ARG(ap, T) (*(T *)((ap += 8) - 8))

/* FUN_0015abf0 0x15ABF0, 464 bytes (two functions: 0x15ABF0 and 0x15ACE0) */
int FUN_0015abf0(int a0, int *a1, char *a2)
{
    Actor *a = (Actor *)a1[4];
    signed char c;

    g_92ef50 = (unsigned int)VA_ARG(a2, unsigned char) >> 1;
    g_92ef50 &= 3;
    if (a->flipFlags & 2) {
        g_92ef50 = 4 - g_92ef50;
        g_92ef50 &= 3;
    }
    c = g_9bdb4e = VA_ARG(a2, short);
    c /= 2;
    g_9bdb4e = c & 3;
    g_sides[(a->id & 0xC) >> 2].member[(a->id & 0x30) >> 4].m18 = 5;
    fx_runCommand(51, a1, 60, 0);
    return 0;
}

int func_0015ACE0(int a0, int *a1, char *a2)
{
    Actor *a = (Actor *)a1[4];
    short v = VA_ARG(a2, short) / 2;

    switch (v) {
    case 0:
        g_9b4510 = 768 - a->posX;
        break;
    case 1:
        if (a->flipFlags & 2) {
            g_9b4510 = 1504 - a->posX;
        } else {
            g_9b4510 = 32 - a->posX;
        }
        break;
    case 2:
        if (a->flipFlags & 2) {
            g_9b4510 = 32 - a->posX;
        } else {
            g_9b4510 = 1504 - a->posX;
        }
        break;
    }
    g_9b4508 = 0;
    return 0;
}
