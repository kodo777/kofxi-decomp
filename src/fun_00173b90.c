#include "symbols.h"

/* desc: Copies the fields of one 0x28-byte sprite layer record to another. */
int actor_copySpriteLayer(unsigned char *a, unsigned char *b) {
    a[0x11] = b[0x11];
    *(unsigned short *)(a + 8) = *(unsigned short *)(b + 8);
    a[0x12] = b[0x12];
    *(unsigned short *)(a + 0xA) = *(unsigned short *)(b + 0xA);
    *(short *)(a + 0xC) = *(short *)(b + 0xC);
    *(short *)(a + 0xE) = *(short *)(b + 0xE);
    a[0x13] = b[0x13];
    a[0x14] = b[0x14];
    a[0x15] = b[0x15];
    *(int *)a = *(int *)b;
    a[0x18] = b[0x18];
    a[0x19] = b[0x19];
    a[0x1A] = b[0x1A];
    a[0x1B] = b[0x1B];
    a[0x1C] = b[0x1C];
    *(short *)(a + 0x26) = *(short *)(b + 0x26);
    return 0;
}
