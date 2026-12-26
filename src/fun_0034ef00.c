/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1dfbe90 g_1dfbe90_shared_h
#include "symbols.h"
#undef g_1dfbe90

/* a room list entry, 0x4C bytes */
typedef struct {
    unsigned short name[16];    /* 0x00 */
    signed char str[32];        /* 0x20 */
    unsigned char state;        /* 0x40 0 = empty, 1 = open */
    unsigned char kind;         /* 0x41 0 = can be joined */
    unsigned char flags;        /* 0x42 */
    unsigned char count;        /* 0x43 */
    unsigned char icon;         /* 0x44 */
    int id;                     /* 0x48 */
} Room34ef00;
/* the create-room request, 0x37C bytes */
typedef struct {
    int i00;
    int i04;
    int i08;
    signed char pad0c[68];
    signed char name[140];      /* 0x50 */
    unsigned int flags;         /* 0xDC the four room option bytes */
    signed char pad0e0[668];
} Req34ef00;
extern Room34ef00 *g_3d4088;
extern int g_1de4368;
extern signed char s_9e9550[];
extern signed char D_9e9570[];
extern volatile unsigned short g_1dfbe90;
unsigned short pad_readButtons(int, int, int);
unsigned char menu_stepIndexUpDown(unsigned char, unsigned char, unsigned short);
void FUN_0014e3f0(int, int);
void net_startScreenExit(void *);
void FUN_0034ef00(void);
void net_autoMatchInit(void);
void FUN_002099d0(void *);

/* FUN_0034ef00 0x34EF00, 1088 bytes */
/* desc: Network room list screen step: page through the list (refetch on a page change or after 300 frames), move the cursor over
 * the open rooms, and on circle create a room (an empty slot: request with the option bytes) or join the selected one; triangle exits. */
void FUN_0034ef00(void)
{
    Req34ef00 m;
    int i;
    int n;
    unsigned short k;
    int old;
    unsigned char v;
    int f;
    g_1dfbe90++;
    if (g_1dfbe90 >= 300) {
        FUN_002099d0(net_requestRoomListPage);
        return;
    }
    k = pad_readButtons(3, 2, 0);
    old = g_1de4370;
    if (k & 0x200) {
        if (old < g_1de4368) {
            FUN_0014e3f0(0x125, 0);
            g_1de4370++;
        } else {
            FUN_0014e3f0(0x13E, 0);
        }
    }
    if (k & 0x100) {
        if (g_1de4370) {
            FUN_0014e3f0(0x125, 0);
            g_1de4370--;
        } else {
            FUN_0014e3f0(0x13E, 0);
        }
    }
    if (old != g_1de4370) {
        FUN_002099d0(net_requestRoomListPage);
        return;
    }
    n = 0;
    for (i = 0; i < 7; i++) {
        if (g_3d4088[i].state) {
            n++;
        }
    }
    if (n < g_1de4378) {
        g_1de4378 = n;
    }
    if (n != 0) {
        g_1de4378 = menu_stepIndexUpDown(n + 1, g_1de4378, k);
    }
    if (k & 0x2000) {
        if (g_3d4088[g_1de4378].state == 0) {
            FUN_0014e3f0(0x126, 0);
            if (g_1dedd90 && g_1dfbea9) {
                g_1dfbe70 = 0;
                FUN_002099d0(net_autoMatchInit);
                return;
            }
            FUN_001272d8(&m, 0, 0x37C);
            v = (g_1dedd90 == 0) ? (g_9e94f0) : (g_9e94f8);
            f = 0;
            f += g_1dfbeaa;
            f <<= 8;
            f += v;
            f <<= 8;
            f += g_1dfbea9;
            f <<= 8;
            f += g_1dfbea8;
            m.i00 = 1;
            m.i04 = 0;
            m.i08 = 0;
            g_1de4308 = g_1dfbea8;
            m.flags = f;
            FUN_00129f70(m.name, s_9e9550);
            FUN_0020fe58(g_1ddeab8, 0x1110, &m, 0x37C);
            net_setAwaitReplyNext(net_createRoomReply);
        } else {
            if ((*(g_3d4088 + g_1de4378)).kind == 0) {
                if (g_3d4088[g_1de4378].state == 1) {
                    FUN_0014e3f0(0x126, 0);
                    g_1de4308 = (*(g_1de4378 + g_3d4088)).icon;
                    g_3d40b0 = (*(g_1de4378 + g_3d4088)).id;
                    g_9e9500 = (*(g_1de4378 + g_3d4088)).count;
                    if (g_1dedd90) {
                        if (g_9e9500 <= 0) {
                            g_9e9500 = 1;
                        }
                        if (g_9e9500 > 99) {
                            g_9e9500 = 99;
                        }
                    }
                    FUN_00129f70(D_9e9570, (*(g_3d4088 + g_1de4378)).str);
                    FUN_002099d0(net_sendCreateRoomRequest);
                } else {
                    if ((*(g_3d4088 + g_1de4378)).state) {
                        FUN_002099d0(net_searchFoundInit);
                    }
                    return;
                }
            } else {
                FUN_002099d0(net_roomUnavailableInit);
                return;
            }
        }
        return;
    }
    if (k & 0x4000) {
        FUN_0014e3f0(0x13E, 0);
        net_startScreenExit(FUN_003507f0);
    }
}
