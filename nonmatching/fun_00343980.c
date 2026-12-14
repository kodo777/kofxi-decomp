/* NON-MATCHING best attempt: best 99.9%: only clamp 'li a0,99; sb a0' (ours v1; reg-lowerfree, v1 must be busy in target). Parked retry 2026-12-15 tried (all exactly unchanged, no other word moved): pragma opt_dead_assignments off; opt_propagation off; both together with setLv returning v into a2 (keep v live past the 99); level var shared with w (unk48, a0 node) so 99 is a def of an a0 user var. opt_common_subs off worse (li 7 at end also flips). Earlier: reuse r, g=r=99, inline setLv(int) kept, setLv(uchar) worse, g=99 direct, uchar lvl. Permuter x2 nothing. Likely needs a hidden v1 neighbour live over the clamp (an address/CSE temp or residue) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_00193980 FUN_00193980_shared_h
#define net_compareName32 FUN_00343020_shared_h
#define net_checkLinkTimeout FUN_00343100_shared_h
#define sys_releaseSceneSystems FUN_00343330_shared_h
#define net_sendRequest1140 FUN_00343740_shared_h
#define net_sendRequest1120 FUN_00343880_shared_h
#define net_abortSession FUN_00346c60_shared_h
#define net_getNameListFlagsFiltered FUN_0034a590_shared_h
#define FUN_0034dfa0 FUN_0034dfa0_shared_h
#define net_searchNotFoundInit FUN_0034f5e0_shared_h
#define FUN_003507b0 FUN_003507b0_shared_h
#define FUN_00350850 FUN_00350850_shared_h
#define FUN_00350950 FUN_00350950_shared_h
#include "symbols.h"
#undef FUN_00193980
#undef net_compareName32
#undef net_checkLinkTimeout
#undef sys_releaseSceneSystems
#undef net_sendRequest1140
#undef net_sendRequest1120
#undef net_abortSession
#undef net_getNameListFlagsFiltered
#undef FUN_0034dfa0
#undef net_searchNotFoundInit
#undef FUN_003507b0
#undef FUN_00350850
#undef FUN_00350950

extern void FUN_002249a0(void);
extern void FUN_0020ed98(int *p);
extern int  FUN_0020f2a8(int h);
extern void FUN_0020fea0(int h, void *a, void *b, int n);
extern void FUN_00210d58(int h);
extern void FUN_00210be0(int h, int *out, void *buf, int n);
extern void FUN_001010b8(int a);
extern void FUN_0010f948(char *s, int n);
extern void FUN_002099d0(void (*fn)(void));
extern void net_abortSession(int a);
extern int  net_compareName32(void *a, void *b);
extern int  net_checkLinkTimeout(void);
extern void sys_releaseSceneSystems(void);
extern void net_sendRequest1140(int a);
extern void FUN_003437a0(void);
extern void net_sendRequest1120(void);
extern unsigned char net_getNameListFlagsFiltered(void *p);
extern int  FUN_002ece10(int *a, int *b);
extern void FUN_0020d6c0(void *a, void *b);
extern void FUN_00193980(void);
extern void FUN_0034dfa0(void);
extern void FUN_003507b0(void);
extern void FUN_00350850(void);
extern void FUN_00350950(void);
extern void net_searchNotFoundInit(void);
extern char s_4050f0[];
extern char s_9e9530[];
extern char D_9e9570[];
extern char D_1ddfe70[];
extern int s_1ddfe60;
extern int s_1ddfe58;

struct SV {
    char pad0[0x20];
    char name[0x20];
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    char rest[0x2000 - 0x50];
};
extern struct SV g_1dedddc0;

static inline int setLv(int v)
{
    g_9e9500 = v;
    if (g_9e9500 <= 0) {
        v = 1;
        g_9e9500 = 1;
    }
    if (g_1dedd90 && (v & 0xFF) > 99) {
        v = 99;
        g_9e9500 = v;
    }
    return v;
}

/* FUN_00343980 0x343980, 1648 bytes */
#pragma push
#pragma opt_dead_assignments off
#pragma opt_propagation off
void FUN_00343980(void)
{
    char buf[1024];
    int out;
    int r;
    int cnt;

    if (g_9e9478 == 0) {
        return;
    }
    {
        FUN_002249a0();
        FUN_0020ed98(&g_1ddeac0);
        if (g_1ddeac0) {
            r = FUN_0020f2a8(g_1ddeac0);
            g_1ddeac8 = r;
            switch (r) {
            case 3:
                FUN_001272d8(D_1ddfe70, 0, 0x10);
                FUN_001272d8(&g_1dedddc0, 0, 0x2000);
                FUN_0020fea0(g_1ddeac0, D_1ddfe70, &g_1dedddc0, 0x2000);
                FUN_00210d58(g_1ddeac0);
                if ((g_9e9478 & 0x7F0000) && g_1dfbdc8) {
                    switch (g_1ddfe72) {
                    case 0x1111:
                        net_sendRequest1120();
                        g_1dfbdc8 = 0;
                        break;
                    case 0x1141:
                        FUN_003437a0();
                        break;
                    }
                }
                break;
            case 4:
                FUN_001272d8(D_1ddfe70, 0, 0x10);
                FUN_001272d8(&g_1dedddc0, 0, 0x2000);
                FUN_0020fea0(g_1ddeac0, D_1ddfe70, &g_1dedddc0, 0x2000);
                FUN_00210d58(g_1ddeac0);
                if (g_1ddfe7b) {
                    if (g_9e9478 & 0x7F0000) {
                        net_abortSession(14);
                    } else {
                        net_abortSession(15);
                    }
                } else if (g_9e9478 & 0x7F0000) {
                    switch (g_1ddfe72) {
                    case 0x1142: {
                        struct SV *s = &g_1dedddc0;
                        if (g_9e9490 == 0) {
                            if (net_compareName32(g_1dedda0, s) && s->unk40 == 0) {
                                int a2;
                                unsigned char v;
                                int w;
                                FUN_00129f70(D_9e9570, s->name);
                                w = s->unk4c;
                                g_9e9500 = w;
                                if (g_9e9500 <= 0) {
                                    w = 1;
                                    g_9e9500 = 1;
                                }
                                if (g_1dedd90 && (w & 0xFF) > 99) {
                                    w = 99;
                                    g_9e9500 = w;
                                }
                                FUN_0020d6c0(s_9e9530, D_9e9570);
                                v = net_getNameListFlagsFiltered(s_9e9530);
                                a2 = g_1dedd90;
                                if (a2 && g_1dfbea9) {
                                    if (v & 1) {
                                        g_1dfbdc8 = 1;
                                        net_sendRequest1140(1);
                                        break;
                                    } else if (g_1dfbeab == 3 && !(v & 2)) {
                                        g_1dfbdc8 = 1;
                                        net_sendRequest1140(1);
                                        break;
                                    }
                                }
                                {
                                    int hi;
                                    int ww;
                                    w = s->unk48;
                                    g_1de4308 = g_1dfbea8;
                                    hi = (w >> 8) & 0xFF;
                                    ww = w & 0xFF;
                                    if (a2 && g_1dfbea9 == 1 && (hi & 0xFF) == 2) {
                                        g_1de4308 = ww;
                                    }
                                    pause_close(ww, hi, a2);
                                }
                                slots_releaseAll();
                                slots_resetGlobals();
                                sys_releaseSceneSystems();
                                FUN_002099d0(FUN_00193980);
                            }
                        } else if (g_1dfbea9) {
                            switch (s->unk40) {
                            case 0:
                                FUN_002099d0(FUN_003507b0);
                                break;
                            default:
                                FUN_002099d0(FUN_0034f690);
                                break;
                            }
                        } else {
                            if (s->unk40 == 0) {
                                FUN_002099d0(FUN_003507b0);
                            } else {
                                FUN_002099d0(net_searchNotFoundInit);
                            }
                        }
                        break;
                    }
                    case 0x1152:
                        FUN_002099d0(FUN_00350850);
                        break;
                    case 0x1212:
                        FUN_002099d0(FUN_00350950);
                        break;
                    case 0x1162:
                        if (g_9e9478 & 0x100000) {
                            FUN_002099d0(FUN_0034dfa0);
                        }
                        break;
                    }
                }
                break;
            case -2:
                FUN_00210be0(g_1ddeac0, &out, buf, 0x400);
                FUN_00210d58(g_1ddeac0);
                net_abortSession(13);
                break;
            case 5:
                FUN_001272d8(buf, 0, 0x400);
                FUN_00210be0(g_1ddeac0, &out, buf, 0x400);
                FUN_00210d58(g_1ddeac0);
                net_abortSession(15);
                break;
            case -1:
                FUN_001272d8(buf, 0, 0x400);
                FUN_00210be0(g_1ddeac0, &out, buf, 0x400);
                FUN_00210d58(g_1ddeac0);
                net_abortSession(15);
                break;
            }
        }
        if ((g_9e9478 & 0x7F0000) && net_checkLinkTimeout() < 0) {
            net_abortSession(16);
        }
        if (FUN_002ece10(&s_1ddfe60, &s_1ddfe58) == 7) {
            cnt = 0;
            while (s_1ddfe60 == 7) {
                cnt++;
                FUN_001010b8(0);
                FUN_002249a0();
                FUN_0020ed98(&g_1ddeac0);
                FUN_002ece10(&s_1ddfe60, &s_1ddfe58);
                FUN_0010f948(s_4050f0, cnt);
                if (cnt >= 900) {
                    net_abortSession(9);
                    break;
                }
            }
        }
    }
}
#pragma pop
