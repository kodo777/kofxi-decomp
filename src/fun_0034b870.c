#include "symbols.h"

typedef struct MenuText {
    char pad0[0x58];
    int f58;
    int p5c;
    int f60;
    int p64;
    int f68;
} MenuText;

extern MenuText *g_3d4078;
extern char s_3d83d0[], s_3d84f0[], s_3d86e0[], s_3d86d0[], s_3d86f0[];
extern void FUN_0020df80(char *a, char *b);

/* desc: Draws the text fields of the g_3d4078 record, each group gated by a flag in the record. */
void net_drawInfoPanel(void)
{
    FUN_0020a460();
    FUN_0020e310(s_3d83d0, s_3d84f0);
    if (g_3d4078->f58 != 0) {
        FUN_0020a660(3, 0);
        FUN_0020db00(224, 80, (char *)g_3d4078 + 0x70);
        FUN_0020a660(4, 0);
        FUN_0020db00(224, 119, (char *)g_3d4078 + 0x90);
        FUN_0020a660(3, 0);
        FUN_0020db00(224, 158, (char *)g_3d4078 + 0xB0);
        FUN_0020a660(4, 0);
        FUN_0020db00(224, 197, (char *)g_3d4078 + 0xD0);
        FUN_0020a660(3, 0);
        FUN_0020db00(224, 236, (char *)g_3d4078 + 0xF0);
        FUN_0020a660(4, 0);
        FUN_0020db00(224, 275, (char *)g_3d4078 + 0x110);
        FUN_0020a660(4, 0);
        FUN_0020dc30(5, 224, 353, (unsigned short *)((char *)g_3d4078 + 0x150));
        FUN_0020df80(s_3d83d0, s_3d86e0);
        FUN_0020db00(416, 353, (char *)g_3d4078 + 0x170);
    }
    if (g_3d4078->f68 != 0) {
        FUN_0020dc30(5, 224, 314, (unsigned short *)((char *)g_3d4078 + 0x190));
        FUN_0020df80(s_3d83d0, s_3d86d0);
        FUN_0020db00(416, 314, (char *)g_3d4078 + 0x1B0);
    }
    if (g_3d4078->f60 != 0) {
        FUN_0020a660(3, 0);
        FUN_0020dc30(5, 224, 392, (unsigned short *)((char *)g_3d4078 + 0x1D0));
        FUN_0020df80(s_3d83d0, s_3d86f0);
        FUN_0020db00(416, 392, (char *)g_3d4078 + 0x1F0);
    }
}
