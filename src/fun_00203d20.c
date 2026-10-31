#include "symbols.h"

/* FUN_00203d20 0x203D20, 128 bytes */
typedef struct {
    char pad0[0xAD9];
    unsigned char fAD9;
    char padADA[0xADC - 0xADA];
    unsigned char fADC;
    unsigned char fADD;
    char padADE[0xB01 - 0xADE];
    unsigned char fB01;
    char padB02[0xB04 - 0xB02];
    unsigned char fB04;
    unsigned char fB05;
    char padB06[0xB29 - 0xB06];
    unsigned char fB29;
    char padB2A[0xB2C - 0xB2A];
    unsigned char fB2C;
    unsigned char fB2D;
} S203D20;

extern S203D20 *g_1c09bf8; /* 0x1C09BF8 */

void FUN_00203d20(void)
{
    g_1c09bf8->fADD = 0xFF;
    g_1c09bf8->fB05 = 0xFF;
    g_1c09bf8->fB2D = 0xFF;
    g_1c09bf8->fADC = 0xFF;
    g_1c09bf8->fB04 = 0xFF;
    g_1c09bf8->fB2C = 0xFF;
    g_1c09bf8->fAD9 = 0;
    g_1c09bf8->fB01 = 0;
    g_1c09bf8->fB29 = 0;
}
