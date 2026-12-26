#include "symbols.h"

/* the 0xA0-byte records at 0x9BE8D0, as far as this function writes them */
typedef struct {
    char pad0[2];
    unsigned short x;           /* 0x02 */
    char pad1[8];
    unsigned short y;           /* 0x0C */
    char pad2[6];
    unsigned short z;           /* 0x14 */
    char pad3[0xA0 - 0x16];
} Rec1a3130;

extern Rec1a3130 g_9be8d0[];

/* FUN_001a3130 0x1A3130, 80 bytes */
/* desc: Clears the three halfwords at 0x02, 0x0C and 0x14 of record i at 0x9BE8D0. */
void FUN_001a3130(unsigned char i)
{
    g_9be8d0[i].y = g_9be8d0[i].z = g_9be8d0[i].x = 0;
}
