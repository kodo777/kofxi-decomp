#include "symbols.h"

extern short *FUN_0018a010(int);

/* FUN_0018b4f0 0x18B4F0, 128 bytes */
void FUN_0018b4f0(char *obj)
{
    short *p = FUN_0018a010(*(int *)(obj + 0xdc));
    short a, b;
    *(unsigned int *)(obj + 0x498) &= ~1;
    b = *p;
    a = *(short *)obj;
    if (a != b) {
        if (*(unsigned char *)(obj + 0x8c) & 2) {
            if (b > a) {
                return;
            }
        } else {
            if (a > b) {
                return;
            }
        }
        *(unsigned int *)(obj + 0x498) |= 1;
    }
}
