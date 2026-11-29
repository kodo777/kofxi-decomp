#include "symbols.h"
extern int FUN_002ed2f0(unsigned char *p, int n, char *a, unsigned char *b);
extern void FUN_0010f948(void *, ...);
extern char s_405430[];

#define F(fld) (*((unsigned char *)&g_sides[0].fld + off))

/* net_recvCharaSelect 0x350FF0, 672 bytes */
/* desc: receives the peer's character ids and colours into the opposing side, returning 1 once they arrive */
int net_recvCharaSelect(void)
{
    unsigned char tmp[8];
    unsigned char buf[6];
    int off;

    net_tickTimeout();
    if (FUN_002ed2f0(buf, 8, (char *)tmp, &tmp[7]) != 0 && tmp[7] != g_9e9490) {
        FUN_0010f948(s_405430, buf[0], buf[1], buf[2], buf[3], buf[4], buf[5]);
        off = g_9e9488 * 0x248;
        F(b01) = 0;
        if (g_settings.playStyle == 1) {
            F(b05) = 1;
            F(member[0].m00) = 0;
            F(member[1].m00) = 0;
            F(member[2].m00) = 0;
            F(member[0].charaId) = buf[0] & 0x3f;
            F(member[1].charaId) = buf[0] & 0x3f;
            F(member[2].charaId) = buf[0] & 0x3f;
            F(member[0].m05) = buf[3] & 0xf;
            F(member[1].m05) = buf[3] & 0xf;
            F(member[2].m05) = buf[3] & 0xf;
            F(member[0].m06) = 0;
            F(member[1].m06) = 0;
            F(member[2].m06) = 0;
        } else {
            F(b05) = 3;
            F(member[0].m00) = 0;
            F(member[1].m00) = 0;
            F(member[2].m00) = 0;
            F(member[0].charaId) = buf[0] & 0x3f;
            F(member[1].charaId) = buf[1] & 0x3f;
            F(member[2].charaId) = buf[2] & 0x3f;
            F(member[0].m05) = buf[3] & 0xf;
            F(member[1].m05) = buf[4] & 0xf;
            F(member[2].m05) = buf[5] & 0xf;
            F(member[0].m06) = 0;
            F(member[1].m06) = 0;
            F(member[2].m06) = 0;
        }
        return 1;
    }
    return 0;
}
