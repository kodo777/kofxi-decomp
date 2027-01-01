#include "symbols.h"
/* K&R-style declarations, as the original file had: the definition takes void * where the callers pass int (no one prototype fits both) */
extern void FUN_0020e230();
extern void net_drawRoomRowFrame();

extern char g_3d9090[];
extern char g_3d95a0[];
extern char s_3d9480[];
extern char s_3d94e0[];
extern unsigned short s_3d9580[];
extern unsigned short s_3d9590[];
extern char *g_3d4088;
extern int g_1de4368;
extern void FUN_0020db80(int, int, int, int, int, void *);

/* net_roomListDrawTask 0x34E790, 1312 bytes */
/* desc: Draws the paged list of up to seven rooms with name, status, number and selection frame. */
void net_roomListDrawTask(void)
{
    int i;
    int last = 7;
    int mode;
    int off;
    int y;

    FUN_0020a460();
    FUN_0020e310(g_3d9090, g_3d95a0);
    FUN_0020e4c0(g_1dedd90, g_3d9090, s_3d9480);
    FUN_0020e500(g_1de4370 + 1, 7, g_3d9090, s_3d9580);
    FUN_0020e500(g_1de4368 + 1, 7, g_3d9090, s_3d9590);
    for (i = 0, off = 0, y = 0x78; i < 7; i++, off += 0x4c, y += 0x20) {
        if (*(unsigned char *)(g_3d4088 + off + 0x40) != 0) {
            if (i & 1)
                mode = 4;
            else
                mode = 3;
            net_drawRoomRowFrame(mode, y, i == g_1de4378);
            if ((unsigned int)(*(unsigned char *)(g_3d4088 + off + 0x41) - 1) < 2) {
                FUN_0020e230(g_3d9090, 0x3c, 0x48, y, 0, 0, mode, 0, 0x80);
            } else {
                char *p;
                FUN_0020a660(mode, 0);
                p = g_3d4088 + off;
                if (*(unsigned char *)(p + 0x42) & 1) {
                    FUN_0020db80(0x40, y, 0xff, 0x40, 0x40, p);
                } else if (*(unsigned char *)(p + 0x42) & 2) {
                    FUN_0020db80(0x40, y, 0x40, 0xff, 0x40, p);
                } else {
                    FUN_0020db00(0x40, y, p);
                }
                if (*(unsigned char *)(g_3d4088 + off + 0x43) == 0 || *(unsigned char *)(g_3d4088 + off + 0x43) > 100) {
                    FUN_0020e230(s_3d94e0, 10, 0x160, y, 0, 0, mode, 0, 0x80);
                    FUN_0020e230(s_3d94e0, 10, 0x180, y, 0, 0, mode, 0, 0x80);
                    FUN_0020e230(s_3d94e0, 10, 0x1a0, y, 0, 0, mode, 0, 0x80);
                } else {
                    FUN_0020e230(s_3d94e0, *(unsigned char *)(g_3d4088 + off + 0x43) / 100, 0x160, y, 0, 0, mode, 0, 0x80);
                    FUN_0020e230(s_3d94e0, *(unsigned char *)(g_3d4088 + off + 0x43) % 100 / 10, 0x180, y, 0, 0, mode, 0, 0x80);
                    FUN_0020e230(s_3d94e0, *(unsigned char *)(g_3d4088 + off + 0x43) % 10, 0x1a0, y, 0, 0, mode, 0, 0x80);
                }
                if (*(unsigned char *)(g_3d4088 + off + 0x40) == 1) {
                    FUN_0020e230(g_3d9090, 0x3a, 0x1e8, y, 0, 0, mode, 0, 0x80);
                    FUN_0020e230(g_3d9090, 0x3b, 0x1e8, y, 0, 0, 6, 0, 0x80);
                } else {
                    FUN_0020e230(g_3d9090, 0x39, 0x1e8, y, 0, 0, mode, 0, 0x80);
                }
            }
        } else if (i < last) {
            last = i;
        }
    }
    mode = (last & 1) ? 4 : 3;
    y = last * 32 + 0x78;
    net_drawRoomRowFrame(mode, y, last == g_1de4378);
    FUN_0020e230(g_3d9090, 0x3f, 0x90, y, 0, 0, mode, 0, 0x80);
    FUN_0020e230(g_3d9090, 0x3d, 0x138, y, 0, 0, mode, 0, 0x80);
}
