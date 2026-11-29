#include "symbols.h"

/* side_clearDamageHistory 0x19FF00, 192 bytes */
/* desc: Zeroes the side's record area from 0x1f0 to 0x23c. */
void side_clearDamageHistory(int slot)
{
    char *p = (char *)&g_sides[slot];
    *(unsigned char *)(p + 0x23c) = 0xff;
    *(short *)(p + 0x214) = 0;
    *(int *)(p + 0x1fc) = 0;
    *(int *)(p + 0x200) = 0;
    *(int *)(p + 0x204) = 0;
    *(int *)(p + 0x208) = 0;
    *(int *)(p + 0x20c) = 0;
    *(int *)(p + 0x1f0) = 0;
    *(int *)(p + 0x1f4) = 0;
    *(int *)(p + 0x1f8) = 0;
    *(int *)(p + 0x1f4) = 0;
    *(int *)(p + 0x1f8) = 0;
    *(int *)(p + 0x1fc) = 0;
    *(int *)(p + 0x200) = 0;
    *(int *)(p + 0x204) = 0;
    *(int *)(p + 0x208) = 0;
    *(int *)(p + 0x20c) = 0;
    *(short *)(p + 0x216) = 0;
    *(short *)(p + 0x218) = 0;
    *(short *)(p + 0x21a) = 0;
    *(short *)(p + 0x21c) = 0;
    *(short *)(p + 0x21e) = 0;
    *(short *)(p + 0x220) = 0;
    *(short *)(p + 0x222) = 0;
    *(short *)(p + 0x224) = 0;
    *(short *)(p + 0x226) = 0;
    *(short *)(p + 0x228) = 0;
    *(short *)(p + 0x22a) = 0;
    *(short *)(p + 0x22c) = 0;
    *(short *)(p + 0x22e) = 0;
    *(short *)(p + 0x230) = 0;
    *(short *)(p + 0x232) = 0;
    *(short *)(p + 0x234) = 0;
    *(short *)(p + 0x236) = 0;
    *(short *)(p + 0x238) = 0;
    *(short *)(p + 0x23a) = 0;
    *(unsigned char *)(p + 0x23c) = 0;
}
