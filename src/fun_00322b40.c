#include "symbols.h"

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    char unkC;
} S_00322b40;

/* FUN_00322b40 0x322B40, 32 bytes */
void FUN_00322b40(S_00322b40 *p)
{
    p->unk8 = 0xFF;
    p->unk4 = 0xFF;
    p->unkC = 0;
    p->unk0 = 0;
}
