/* NON-MATCHING best attempt: best 99.9%: fixed slti at via (lvl&0xFF) > 99 (not 100<=), unk48 order via separate hi then ww=w&0xFF locals after the g_1de4308 store. Left: clamp 'li a0,99; sb a0' (ours v1) - tried g_9e9500=99 direct, uchar lvl + lvl=99 chain (worse). Permuter candidate (regalloc only) */
#include "symbols.h"

extern void FUN_002249a0(void);
extern void FUN_0020ed98(int *p);
extern int  FUN_0020f2a8(int h);
extern void FUN_0020fea0(int h, void *a, void *b, int n);
extern void FUN_00210d58(int h);
extern void FUN_00210be0(int h, int *out, void *buf, int n);
extern void FUN_001010b8(int a);
extern void FUN_0010f948(char *s, int n);
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_00346c60(int a);
extern int  FUN_00343020(void *a, void *b);
extern int  FUN_00343100(void);
extern void FUN_00343330(void);
extern void FUN_00343740(int a);
extern void FUN_003437a0(void);
extern void FUN_00343880(void);
extern unsigned char FUN_0034a590(void *p);
extern int  FUN_002ece10(int *a, int *b);
extern void FUN_0020d6c0(void *a, void *b);
extern void FUN_00193980(void);
extern void FUN_0034dfa0(void);
extern void FUN_003507b0(void);
extern void FUN_00350850(void);
extern void FUN_00350950(void);
extern void FUN_0034f5e0(void);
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

/* FUN_00343980 0x343980, 1648 bytes */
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
                        FUN_00343880();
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
                        FUN_00346c60(14);
                    } else {
                        FUN_00346c60(15);
                    }
                } else if (g_9e9478 & 0x7F0000) {
                    switch (g_1ddfe72) {
                    case 0x1142: {
                        struct SV *s = &g_1dedddc0;
                        if (g_9e9490 == 0) {
                            if (FUN_00343020(g_1dedda0, s) && s->unk40 == 0) {
                                int lvl;
                                int a2;
                                unsigned char v;
                                FUN_00129f70(D_9e9570, s->name);
                                lvl = s->unk4c;
                                g_9e9500 = lvl;
                                if (g_9e9500 <= 0) {
                                    lvl = 1;
                                    g_9e9500 = 1;
                                }
                                if (g_1dedd90 && (lvl & 0xFF) > 99) {
                                    lvl = 99;
                                    g_9e9500 = lvl;
                                }
                                FUN_0020d6c0(s_9e9530, D_9e9570);
                                v = FUN_0034a590(s_9e9530);
                                a2 = g_1dedd90;
                                if (a2 && g_1dfbea9) {
                                    if (v & 1) {
                                        g_1dfbdc8 = 1;
                                        FUN_00343740(1);
                                        break;
                                    } else if (g_1dfbeab == 3 && !(v & 2)) {
                                        g_1dfbdc8 = 1;
                                        FUN_00343740(1);
                                        break;
                                    }
                                }
                                {
                                    int w = s->unk48;
                                    int hi;
                                    int ww;
                                    g_1de4308 = g_1dfbea8;
                                    hi = (w >> 8) & 0xFF;
                                    ww = w & 0xFF;
                                    if (a2 && g_1dfbea9 == 1 && (hi & 0xFF) == 2) {
                                        g_1de4308 = ww;
                                    }
                                    FUN_00305940(ww, hi, a2);
                                }
                                slots_releaseAll();
                                slots_resetGlobals();
                                FUN_00343330();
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
                                FUN_002099d0(FUN_0034f5e0);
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
                FUN_00346c60(13);
                break;
            case 5:
                FUN_001272d8(buf, 0, 0x400);
                FUN_00210be0(g_1ddeac0, &out, buf, 0x400);
                FUN_00210d58(g_1ddeac0);
                FUN_00346c60(15);
                break;
            case -1:
                FUN_001272d8(buf, 0, 0x400);
                FUN_00210be0(g_1ddeac0, &out, buf, 0x400);
                FUN_00210d58(g_1ddeac0);
                FUN_00346c60(15);
                break;
            }
        }
        if ((g_9e9478 & 0x7F0000) && FUN_00343100() < 0) {
            FUN_00346c60(16);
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
                    FUN_00346c60(9);
                    break;
                }
            }
        }
    }
}
