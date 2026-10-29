#include "symbols.h"

typedef struct Slot {
    unsigned char f0;
    char pad0[0x4140 - 1];
    int f4140;
    int f4144;
    short f4148;
    char pad1[0x4155 - 0x414A];
    unsigned char f4155;
    char pad2[2];
    int f4158;
    char pad3[0x4180 - 0x415C];
} Slot;

extern Slot g_415dc0[14];

/* FUN_0014ca70 0x14CA70, 128 bytes */
void FUN_0014ca70(unsigned char a)
{
    g_415dc0[a].f0 = 0;
    g_415dc0[a].f4140 = 0;
    g_415dc0[a].f4144 = 0;
    g_415dc0[a].f4148 = 0;
    g_415dc0[a].f4158 = 0;
    g_415dc0[a].f4155 = 0;
}
