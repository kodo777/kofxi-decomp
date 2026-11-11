/* NON-MATCHING best attempt: best 100.0% function match but image differs: jump table is 24 bytes (0x3DCDA0-0x3DCDB8) and the following string s_3dcdb8 at 0x3DCDB8 (used by 0x14a9c0) is unaligned, so unit rodata range 16-aligned breaks it. Tried range ..db8 (rodatabin shifts, image grows), range ..dc0 plus owning the 8 string bytes as const char[8]/int[2] after the function: symbol lands at 0x3DCDC0 (padding after table). Needs infra support for 8-aligned rodata ends or a way to place the symbol */
#include "divcheck.h"
#include "symbols.h"

extern char *FUN_00189fe0();
extern char *FUN_0018a010();

/* FUN_00148e90 0x148E90, 400 bytes */
int FUN_00148e90(short *p, char *ctx)
{
    unsigned short type = p[0];
    short b = p[1];
    short c = p[2];
    short d = p[3];
    short go = 0;
    char *r;

    if (p[4]) {
        r = FUN_0018a010(*(int *)(ctx + 0xdc));
    } else {
        r = FUN_00189fe0(*(int *)(ctx + 0xdc));
    }

    switch (c) {
    case 0:
        if (*(unsigned char *)(ctx + 0x438) & 2) {
            go = 1;
        }
        break;
    case 1:
        go = 1;
        break;
    case 2:
        if (*(unsigned short *)(ctx + 0x404) % d == 0) {
            go = 1;
        }
        break;
    }

    if (go) {
        switch (type) {
        case 0: *(short *)(r + 0x4a8) += b; break;
        case 1: *(short *)(r + 0x4b0) += b; break;
        case 2: *(short *)(r + 0x4da) += b; break;
        case 3: *(short *)(r + 0x4c4) += b; break;
        case 4: *(short *)(r + 0x4e0) += b; break;
        case 5: *(short *)(r + 0x4bc) += b; break;
        }
    }
    return 5;
}

/* first 8 bytes of the string at 0x3DCDB8 (the rest, from 0x3DCDC0, stays in rodata7): this unit's
   rodata range must be 16-aligned, so it owns [0x3DCDA0,0x3DCDC0) = jump table (24) + these bytes */
const int s_3dcdb8[2] = { 0x4e554f53, 0x203a2044 };
