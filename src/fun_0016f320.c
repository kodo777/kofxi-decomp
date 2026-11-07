#include "symbols.h"

extern void FUN_0016b500(void *);
extern void FUN_0017ec50(void *);
extern void FUN_00141b90(void *);

/* FUN_0016f320 0x16F320, 176 bytes */
void FUN_0016f320(int *arg)
{
    char *obj = (char *)arg[4];
    unsigned char i;
    FUN_0016b500(obj);
    *(unsigned int *)(obj + 0x48c) &= 0x8080c001;
    i = (*(unsigned int *)(obj + 0xdc) & 0xc) >> 2;
    *(unsigned int *)(obj + 0x48c) |= 0xc000;
    *(unsigned char *)(obj + 0x8c) |= 0x3c;
    *(unsigned short *)(obj + 0x3a4) |= 0x80;
    *(short *)(g_9bdb86 + i * 0x248) = 600;
    *(int *)(obj + 0x270) = 4;
    FUN_0017ec50(obj);
    FUN_00141b90(obj);
}
