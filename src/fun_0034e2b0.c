#include "symbols.h"
/* K&R-style declarations, as the original file had: the definition takes void * where the callers pass int (no one prototype fits both) */
extern void FUN_0020e230();
extern void net_drawRoomRowFrame();

extern char g_3d9090[];
extern char s_3d93c0[];
extern char s_3d9480[];
extern char s_3d94e0[];
extern unsigned char s_3d9568[];
extern unsigned char s_3d9570[];
extern unsigned short s_3d9580[];
extern unsigned short s_3d9590[];
extern char *g_3d4088;
extern int g_1de4368;
extern void FUN_0020db80(int, int, int, int, int, unsigned short *);

/* FUN_0034e2b0 0x34E2B0, 1248 bytes */
void FUN_0034e2b0(void)
{
    int i;
    int first = 7;
    int mode, off, y;
    unsigned char *p;
    unsigned char *q;
    unsigned int t;

    FUN_0020a460();
    FUN_0020e310(g_3d9090, s_3d93c0);
    FUN_0020e4c0(g_1dedd90, g_3d9090, s_3d9480);
    FUN_0020e500(g_1de4370 + 1, 7, g_3d9090, s_3d9580);
    FUN_0020e500(g_1de4368 + 1, 7, g_3d9090, s_3d9590);
    for (i = 0, off = 0, y = 120; i < 7; i++, off += 76, y += 32) {
        if (*(unsigned char *)(g_3d4088 + off + 0x40) != 0) {
            if (i & 1) {
                mode = 4;
            } else {
                mode = 3;
            }
            net_drawRoomRowFrame(mode, y, i == g_1de4378);
            t = *(unsigned char *)(g_3d4088 + off + 0x41);
            if (t - 1 < 2) {
                FUN_0020e230(g_3d9090, 60, 72, y, 0, 0, mode, 0, 128);
            } else {
                FUN_0020a660(mode, 0);
                if (g_1dfbeaa != 0 && ((p = (unsigned char *)(g_3d4088 + off))[0x42] & 1)) {
                    FUN_0020db80(64, y, 255, 64, 64, (unsigned short *)p);
                } else if (g_1dfbeab != 0 && ((p = (unsigned char *)(g_3d4088 + off))[0x42] & 2)) {
                    FUN_0020db80(64, y, 64, 255, 64, (unsigned short *)p);
                } else {
                    FUN_0020db00(64, y, g_3d4088 + off);
                }
                FUN_0020e230(s_3d94e0, *(unsigned char *)(g_3d4088 + off + 0x43) / 10, 328, y, 0, 0, mode, 0, 128);
                FUN_0020e230(s_3d94e0, *(unsigned char *)(g_3d4088 + off + 0x43) % 10, 360, y, 0, 0, mode, 0, 128);
                p = (unsigned char *)(g_3d4088 + off);
                if (*(unsigned char *)(p + 0x40) == 1) {
                    FUN_0020e230(g_3d9090, s_3d9568[*(unsigned char *)(p + 0x44)], 392, y, 0, 0, mode, 0, 128);
                    FUN_0020e230(g_3d9090, 58, 488, y, 0, 0, mode, 0, 128);
                    FUN_0020e230(g_3d9090, 59, 488, y, 0, 0, 6, 0, 128);
                } else {
                    FUN_0020e230(g_3d9090, s_3d9570[*(unsigned char *)(p + 0x44)], 392, y, 0, 0, mode, 0, 128);
                    FUN_0020e230(g_3d9090, 57, 488, y, 0, 0, mode, 0, 128);
                }
            }
        } else if (i < first) {
            first = i;
        }
    }
    if (first & 1) {
        mode = 4;
    } else {
        mode = 3;
    }
    y = (first << 5) + 120;
    net_drawRoomRowFrame(mode, y, first == g_1de4378);
    if (g_1dfbea9 != 0) {
        FUN_0020e230(g_3d9090, 62, 72, y, 0, 0, mode, 0, 128);
    } else {
        FUN_0020e230(g_3d9090, 61, 72, y, 0, 0, mode, 0, 128);
    }
}
