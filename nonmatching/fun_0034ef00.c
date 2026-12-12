/* NON-MATCHING best attempt: best 94.8%: parked retry 2026-11-27 (3 attempts, no gain). Tried: 'q = g_3d4088 + idx*0x4C' (operand swap) = no change at all, addu v1 order still reversed; 'w = a; w += g_1dfbeaa;' = identical to 'a + g_1dfbeaa' (a still in s0, CW does not propagate a==0 through a copy); 'w = 0; w += g_1dfbeaa;' right before the pack frees a from s0 (a in a0 as in target, line 117/196/247 diffs gone) but +4 bytes and eaa/ea9 loaded after the buf stores (92.9%), a==1 arm then branches to the end instead of the lone return; same with 'w = 0; w += eaa' moved before buf[1]=0 (93.5%). Target loads eaa AND ea9 before sw zero 0x34, zero in a1. Next: 'w = 0' with the rest of the pack as ONE expression ((((w+eaa)<<8)+v)<<8+ea9)<<8+ea8, or zero from a separate int local declared/initialised earlier, or permuter on the w=0 shape. Earlier (91.9 -> 94.8): explicit return; in each else arm of the 0x2000 block plus a lone return; after the a==0/a!=0 chain gave the dead branch-likely copies and the unthreaded b at 0x34f2f8; for(;;) wrapper did nothing. Still open: a==1 arm should NOT return (falls to the lone return at 0x34f2f8); g_9e9500 clamp t=1 needs a0 (g_9e9500 = t = 1 adds a daddiu); t0/t1 vs a4/a5 is name-only */
#include "symbols.h"

extern void FUN_0014e3f0(int, int);
extern void FUN_002099d0(void *);
extern int pad_readButtons(int, int, int);
extern int menu_stepIndexUpDown(int, int, int);
extern void net_startScreenExit(void *);
extern void net_searchFoundInit(void);
extern void net_roomUnavailableInit(void);
extern void net_autoMatchInit(void);
extern void net_createRoomReply(void);
extern void net_sendCreateRoomRequest(void);
extern void net_requestRoomListPage(void);
extern void FUN_003507f0(void);
extern char s_9e9550[];
extern int g_1de4368;
extern char *g_3d4088;
extern char D_9e9570[];

/* FUN_0034ef00 0x34EF00, 1088 bytes */
void FUN_0034ef00(void)
{
    int buf[0x37c / 4];
    int s0, s1, i, cnt;
    char *p;
    unsigned char v, t;
    int w;

    (*(volatile unsigned short *)&g_1dfbe90)++;
    if (*(volatile unsigned short *)&g_1dfbe90 >= 300) {
        FUN_002099d0(net_requestRoomListPage);
        return;
    }
    s1 = pad_readButtons(3, 2, 0) & 0xFFFF;
    s0 = g_1de4370;
    if (s1 & 0x200) {
        if (s0 < g_1de4368) {
            FUN_0014e3f0(0x125, 0);
            g_1de4370 = g_1de4370 + 1;
        } else {
            FUN_0014e3f0(0x13E, 0);
        }
    }
    if (s1 & 0x100) {
        if (g_1de4370 != 0) {
            FUN_0014e3f0(0x125, 0);
            g_1de4370 = g_1de4370 - 1;
        } else {
            FUN_0014e3f0(0x13E, 0);
        }
    }
    if (s0 != g_1de4370) {
        FUN_002099d0(net_requestRoomListPage);
        return;
    }
    cnt = 0;
    p = g_3d4088;
    for (i = 0; i < 7; i++) {
        if (*(unsigned char *)(p + 0x40) != 0) cnt++;
        p += 0x4C;
    }
    if (cnt < g_1de4378) g_1de4378 = cnt;
    if (cnt != 0) {
        g_1de4378 = menu_stepIndexUpDown((cnt + 1) & 0xFF, (unsigned char)g_1de4378, s1) & 0xFF;
    }
    if (s1 & 0x2000) {
        char *q = g_1de4378 * 0x4C + g_3d4088;
        unsigned char a = *(unsigned char *)(q + 0x40);
        if (a == 0) {
            FUN_0014e3f0(0x126, 0);
            if (g_1dedd90 != 0 && g_1dfbea9 != 0) {
                g_1dfbe70 = 0;
                FUN_002099d0(net_autoMatchInit);
                return;
            }
            FUN_001272d8(buf, 0, 0x37C);
            if (g_1dedd90 == 0) v = g_9e94f0; else v = g_9e94f8;
            buf[1] = 0;
            buf[0] = 1;
            g_1de4308 = g_1dfbea8;
            buf[2] = 0;
            w = a + g_1dfbeaa;
            w = (w << 8) + v;
            w = (w << 8) + g_1dfbea9;
            w = (w << 8) + g_1dfbea8;
            buf[0xdc / 4] = w;
            FUN_00129f70(&buf[0x50 / 4], s_9e9550);
            FUN_0020fe58(g_1ddeab8, 0x1110, buf, 0x37C);
            net_setAwaitReplyNext(net_createRoomReply);
        } else if (*(unsigned char *)(q + 0x41) == 0) {
            if (a == 1) {
                int off;
                char *r;
                FUN_0014e3f0(0x126, 0);
                off = g_1de4378 * 0x4C;
                r = (char *)(off + (int)g_3d4088);
                g_1de4308 = *(unsigned char *)(r + 0x44);
                g_3d40b0 = *(int *)(r + 0x48);
                t = *(unsigned char *)(r + 0x43);
                g_9e9500 = t;
                if (g_1dedd90 != 0) {
                    if (t <= 0) g_9e9500 = t = 1;
                    if (t > 99) g_9e9500 = 99;
                }
                FUN_00129f70(D_9e9570, g_3d4088 + off + 0x20);
                FUN_002099d0(net_sendCreateRoomRequest);
                return;
            }
            if (a != 0) FUN_002099d0(net_searchFoundInit);
            return;
        } else {
            FUN_002099d0(net_roomUnavailableInit);
            return;
        }
        return;
    } else if (s1 & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(FUN_003507f0);
    }
}
