#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);
extern void FUN_00161f40(int, int, int, int, int, int);

typedef struct {
    short a;
    short pad;
    short b;
    short pad2;
} Ent19c670;

typedef struct {
    char pad0[0xDC];
    int unkDC;
    char pad1[0xF7 - 0xE0];
    unsigned char unkF7;
    char pad2[0x100 - 0xF8];
    Ent19c670 ent[0x30];
    char pad3[0x498 - 0x280];
    int unk498;
} Obj19c670;

/* FUN_0019c670 0x19C670, 176 bytes (two functions) */
void FUN_0019c670(Obj19c670 *a0, unsigned short a1)
{
    a0->ent[a1].a = 0x203;
    a0->ent[a1].b = 0x12C;
    a0->unkF7 = 1;
    a0->unk498 |= 0x40;
    FUN_00161f40(a0->unkDC, 1, 4, 0x30, 8, 1);
}

void FUN_0019c6c0(char *a0)
{
    *(unsigned char *)(a0 + 0xF7) = 1;
    *(int *)(a0 + 0x498) |= 0x40;
    *(int *)(a0 + 0x498) |= 0x20000000;
    array_setS16((short *)(a0 + 652), 0, 23);
    *(int *)(a0 + 0x49C) |= 0x4000000;
}
