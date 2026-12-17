/* NON-MATCHING best attempt: best 94.7%: parked retry 2026-12-15 (3 attempts): seeded file lacked its opening /* (fixed); commuted sp[0x37] sum (ea8 + (ea9 + (v + (..)<<8)<<8)<<8) gives identical code (operand order is normalised, not from source); #pragma opt_propagation off worse (extra saved reg, frame 0x400). Real gap: in ours a0/a1 for FUN_00129f70 (sp+0xc0, s_9e9550) and li 1/sw sp[0] are scheduled before the sum chain, target computes eaa/ea9/ea8 sum first and sets the args last. Untried: sum into a local before sp[0]=1, args via locals, permuter on the else branch */
/* Earlier: local char *b = g_3d4088 for the 0x44/0x41 reads and the 129f70 arg fixed the tail reload (91.3->93.7); 99 < g_9e9500 fixed slti at; sp[0x37] index fixed (was 0x4c), sp[1]+eaa gives the move a3,zero (size now equal). Left: addu a3,s0,v0 operand order (o+b and b+o both give v0,s0) at 0x34fa00/0x34fa44; else-branch scheduling of sp stores/ea8 load vs target. */
#include "symbols.h"

extern char g_1dedddc0[];
struct Hdr { int n; int cnt; };
extern int g_1de4368;
extern char *g_3d4088;
extern char g_1dfbdd0[];
struct E { char pad[0x41]; unsigned char c41; char c42; unsigned char c43; unsigned char c44; char pad2[3]; int w48; };
extern char D_9e9570[];
extern char s_9e9550[];
extern void clearBuf_1de4380(void);
extern void FUN_0020d6c0(void *, void *);
extern unsigned char net_getNameListFlags(void *);
extern int net_isNameInList(int, void *);
extern unsigned char net_getNameListFlagsFiltered(void *);
extern void FUN_002099d0(void *);
extern void *FUN_00127120(void *, void *, int);
extern void net_sendCreateRoomRequest(void);
extern void net_autoMatchRetryRequestPage(void);
extern void net_createRoomReply(void);
extern void net_autoMatchRequestPage(void);

/* FUN_0034f790 0x34F790, 1232 bytes */
void FUN_0034f790(void)
{
    int i;
    unsigned short sel;
    struct Hdr *h = (struct Hdr *)g_1dedddc0;
    unsigned int t;
    unsigned char c;

    clearBuf_1de4380();
    sel = 0xffff;
    g_1de4368 = h->n / 20;
    if (g_1dfbe70 < 5 && h->cnt != 0) {
        for (i = 0; i < h->cnt; i++) {
#define p ((char *)h + i * 0xd8)
#define off (i * 0x4c)
            FUN_0020d6c0(g_3d4088 + off, p + 0xc);
            FUN_00129f70(g_3d4088 + off + 0x20, p + 0xc);
            t = *(unsigned int *)(p + 0x98);
            *(char *)(g_3d4088 + off + 0x40) = *(int *)(p + 0x38);
            *(char *)(g_3d4088 + off + 0x43) = t >> 16;
            *(char *)(g_3d4088 + off + 0x44) = t;
            *(int *)(g_3d4088 + off + 0x48) = *(int *)(p + 8);
            *(char *)(g_3d4088 + off + 0x42) = net_getNameListFlags(g_3d4088 + off);
            c = t >> 8;
            if (c != 0)
                *(char *)(g_3d4088 + off + 0x41) = c;
            if (g_1dfbea9 == 1 || g_1dfbea8 == *(unsigned char *)(g_3d4088 + off + 0x44)
                || (g_1dfbea9 == 2 && *(unsigned char *)(g_3d4088 + off + 0x41) == 1)) {
                if (*(unsigned char *)(g_3d4088 + off + 0x40) == 1 && net_isNameInList(g_1dfbe70, g_3d4088 + off) == 0) {
                    if (g_1dfbea9 != 0) {
                        unsigned int r = net_getNameListFlagsFiltered(g_3d4088 + off);
                        if (!(r & 1)) {
                            sel = i;
                            if (g_1dfbeab == 0)
                                break;
                            if (!(r & 2))
                                sel = 0xffff;
                        }
                    } else {
                        sel = i;
                    }
                }
            }
#undef p
#undef off
        }
    }
    if (sel != 0xffff) {
        char *b = g_3d4088;
        int o = sel * 0x4c;
        char *q;
        *(volatile unsigned char *)&g_1de4308 = *(unsigned char *)(b + o + 0x44);
        if (g_1dfbea9 == 2 && *(unsigned char *)(b + o + 0x41) == 1)
            g_1de4308 = g_1dfbea8;
        q = g_3d4088 + o;
        g_3d40b0 = *(int *)(q + 0x48);
        g_9e9500 = *(unsigned char *)(q + 0x43);
        if (g_9e9500 <= 0)
            g_9e9500 = 1;
        if (g_1dedd90 != 0 && 99 < g_9e9500)
            g_9e9500 = 99;
        FUN_00129f70(D_9e9570, b + o + 0x20);
        FUN_00127120(g_1dfbdd0 + (g_1dfbe70 << 5), g_3d4088 + o, 0x20);
        g_1dfbe70++;
        FUN_002099d0(net_sendCreateRoomRequest);
    } else if (g_1de4370 == g_1de4368) {
        if (g_1dfbeab == 2) {
            g_1de4370 = 0;
            FUN_002099d0(net_autoMatchRetryRequestPage);
        } else {
            int sp[0xdf];
            unsigned char v = g_1dedd90 == 0 ? g_9e94f0 : g_9e94f8;
            FUN_001272d8(sp, 0, 0x37c);
            sp[1] = 0;
            sp[0] = 1;
            g_1de4308 = g_1dfbea8;
            sp[2] = 0;
            sp[0x37] = ((((((sp[1] + g_1dfbeaa) << 8) + v) << 8) + g_1dfbea9) << 8) + g_1dfbea8;
            FUN_00129f70((char *)sp + 0x50, s_9e9550);
            FUN_0020fe58(g_1ddeab8, 0x1110, sp, 0x37c);
            net_setAwaitReplyNext(net_createRoomReply);
        }
    } else {
        g_1de4370++;
        FUN_002099d0(net_autoMatchRequestPage);
    }
}
