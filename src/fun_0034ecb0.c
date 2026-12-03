#include "symbols.h"
extern void FUN_0034e2b0(void);
extern void FUN_0034ef00(void);
extern void FUN_0020d6c0(void *dst, void *src);
extern void net_startScreenEnter(void *);
extern void FUN_002099d0();
extern int g_1de4368;
extern char *g_3d4088;
extern int g_1dedddc0[];

/* net_roomListReply 0x34ECB0, 592 bytes */
/* desc: Parses the room list reply into g_3d4088 entries and enters or resumes the room list screen. */
void net_roomListReply(void)
{
    int i;
    struct { int a; int n; } *b = (void *)g_1dedddc0;
    char *p;
    int off;
    unsigned int v;
    int a;
    int n;

    clearBuf_1de4380();
    a = b->a / 8;
    n = b->n;
    g_1de4368 = a;
    if (n != 0) {
        i = 0;
        if (i < b->n) {
        p = (char *)b;
        off = 0;
        do {
            v = *(unsigned int *)(p + 0x98);
            FUN_0020d6c0(g_3d4088 + off, p + 0xC);
            FUN_00129f70(g_3d4088 + off + 0x20, p + 0xC);
            (g_3d4088 + off)[0x40] = *(int *)(p + 0x38);
            (g_3d4088 + off)[0x43] = v >> 16;
            (g_3d4088 + off)[0x41] = v >> 8;
            (g_3d4088 + off)[0x44] = v;
            *(int *)(g_3d4088 + off + 0x48) = *(int *)(p + 8);
            (g_3d4088 + off)[0x42] = net_getNameListFlags(g_3d4088 + off);
            if (g_1dedd90 == 0) {
                (g_3d4088 + off)[0x41] = 0;
            }
            if (g_1dedd90 != 0) {
                unsigned char *q = (unsigned char *)(g_3d4088 + off) + 0x43;
                if (*q > 99) {
                    *q = 99;
                }
            }
            p += 0xD8;
            off += 0x4C;
            i++;
        } while (i < b->n);
        }
    } else if (a < g_1de4370) {
        g_1de4370 = a;
        FUN_002099d0(net_requestRoomListPage, a);
        return;
    }
    g_1dfbe90 = 0;
    if (g_1de4378 < 0) {
        g_1de4378 = 0;
        if (g_1dedd90 == 0) {
            task_setOrCreate(net_roomListDrawTask, 1);
        } else {
            task_setOrCreate(FUN_0034e2b0, 1);
        }
        net_startScreenEnter(FUN_0034ef00);
    } else {
        FUN_002099d0(FUN_0034ef00);
    }
}
