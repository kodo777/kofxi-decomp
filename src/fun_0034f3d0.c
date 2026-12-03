#include "symbols.h"

extern char g_1dedddc0[];
struct Hdr { int n; int cnt; };
extern int g_1de4368;
extern char *g_3d4088;
extern void FUN_0020d6c0(void *, void *);
extern void FUN_002099d0(void *);

/* net_findRoomReply 0x34F3D0, 400 bytes */
/* desc: Parses a 20-entry room page, looks for the id g_3d40b0 and goes to search found, the next page or not found. */
void net_findRoomReply(void)
{
    int i;
    struct Hdr *h = (struct Hdr *)g_1dedddc0;
    unsigned int t;

    clearBuf_1de4380();
    g_1de4368 = h->n / 20;
    if (h->cnt != 0) {
        for (i = 0; i < h->cnt; i++) {
#define p ((char *)h + i * 0xd8)
#define off (i * 0x4c)
            FUN_0020d6c0(g_3d4088 + off, p + 0xc);
            t = *(unsigned int *)(p + 0x98);
            *(char *)(g_3d4088 + off + 0x40) = *(int *)(p + 0x38);
            *(char *)(g_3d4088 + off + 0x43) = t >> 16;
            *(char *)(g_3d4088 + off + 0x44) = t;
            *(int *)(g_3d4088 + off + 0x48) = *(int *)(p + 8);
            *(char *)(g_3d4088 + off + 0x42) = net_getNameListFlags(g_3d4088 + off);
            if (g_3d40b0 == *(int *)(g_3d4088 + off + 0x48)) {
                FUN_002099d0(net_searchFoundInit);
                return;
            }
#undef p
#undef off
        }
    }
    if (g_1de4370 == g_1de4368) {
        FUN_002099d0(net_searchNotFoundInit);
    } else {
        g_1de4370++;
        FUN_002099d0(FUN_0034f360);
    }
}
