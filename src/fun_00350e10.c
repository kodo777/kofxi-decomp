#include "symbols.h"

extern unsigned char g_1de4318[];
extern char s_4053d0[];
extern char s_4053f0[];
extern void FUN_0010f948(char *fmt, ...);
extern int FUN_002ed460(unsigned char *p, int n);

#define F(k, f) (*(unsigned char *)((char *)&g_sides[0].member[k].f + g_9e9490 * 0x248))

/* fun_00350e10 0x350E10, 480 bytes */
/* desc: sends the local team's character ids and colours to the peer and records the picks, returning 1 once sent */
int net_sendCharaSelect(void)
{
    unsigned char buf[6];
    net_tickTimeout();
    buf[0] = F(0, charaId);
    buf[1] = F(1, charaId);
    buf[2] = F(2, charaId);
    buf[3] = F(0, m05) | (F(0, m06) << 4);
    buf[4] = F(1, m05) | (F(1, m06) << 4);
    buf[5] = F(2, m05) | (F(2, m06) << 4);
    FUN_0010f948(s_4053d0);
    if (FUN_002ed460(buf, 8) != 0) {
        FUN_0010f948(s_4053f0, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5]);
        g_1de4318[0] = F(0, charaId) + 1;
        g_1de4318[1] = F(1, charaId) == 255 ? 255 : F(1, charaId) + 1;
        g_1de4318[2] = F(2, charaId) == 255 ? 255 : F(2, charaId) + 1;
        g_1de4318[3] = 255;
        return 1;
    }
    return 0;
}
