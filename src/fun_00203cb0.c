#include "symbols.h"

/* FUN_00203cb0 0x203CB0, 112 bytes */
typedef struct {
    char pad0[0x824];
    short f824;
    short f826;
    char pad828[0x854 - 0x828];
    unsigned char f854;
    unsigned char f855;
    char pad856[0x860 - 0x856];
    short f860;
    short f862;
    int f864;
    int f868;
} S203CB0;

extern S203CB0 *g_1c09bf8; /* 0x1C09BF8 */

void FUN_00203cb0(void)
{
    g_1c09bf8->f824 = 0;
    g_1c09bf8->f826 = 0;
    g_1c09bf8->f854 = 1;
    g_1c09bf8->f855 = 1;
    g_1c09bf8->f864 = 0;
    g_1c09bf8->f868 = 0;
    g_1c09bf8->f860 = 0;
    g_1c09bf8->f862 = 0;
}
