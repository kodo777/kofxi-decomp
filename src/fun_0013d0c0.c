#include "symbols.h"

extern int FUN_0018a010(int p);
extern void FUN_0013faf0(int a, char *o);

/* FUN_0013d0c0 0x13D0C0, 144 bytes */
void FUN_0013d0c0(char *o)
{
    if (FUN_0018a010(*(int *)(o + 0xdc)) != 0) {
        if (*(int *)(o + 0x23c) & 0x80) {
            FUN_0013faf0(2, o);
        } else if (*(unsigned char *)(o + 0x21c) == 0xb) {
            FUN_0013faf0(1, o);
        } else {
            FUN_0013faf0(0, o);
        }
        *(int *)(o + 0x238) &= ~0x40;
    }
}
