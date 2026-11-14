/* NON-MATCHING best attempt: best 99.2%: only block layout after FUN_0017fdd0 test differs (target beqzl into call block + b to shared 5f0 decrement, 816 vs 812 bytes); tried ==0/!/goto L/else goto L; hoisted v/s0 loads, 0x8c if/else toggle, merged tail cond all matched */
#include "symbols.h"

extern void FUN_00180070(char *p);
extern void FUN_00180130(char *p);
extern void FUN_00180170(char *p);
extern void FUN_001800f0(char *p);
extern int FUN_00180230(unsigned a, char *p, unsigned char c);
extern short FUN_0017fe30(char *obj, int unused, int idx, unsigned short *out);
extern int FUN_0017fdd0(char *p, int c);
extern void FUN_00185fc0(char *p);
extern void FUN_0012fe90(unsigned x, int a);
extern void FUN_0016abf0(char *p);
extern void FUN_0016b220(char *p);
extern void FUN_0016af30(char *p);
extern void FUN_0014e3f0(int, char *);
extern void FUN_001645e0(int a, int b, int c);

/* FUN_00163e80 0x163E80, 816 bytes */
void FUN_00163e80(char *p)
{
    unsigned short sp;
    short r;
    int k;
    char *s0;
    unsigned short v;

    sp = 0;
    if (*(unsigned char *)(p + 0x35c) == 1)
        FUN_00185fc0(p);
    if (*(unsigned char *)(p + 0x36c) == 1) {
        FUN_00180070(p);
        *(int *)(p + 0x518) = *(int *)(p + 0x374);
        FUN_00180130(p);
        *(unsigned char *)(p + 0x5f0) -= 1;
        *(int *)(p + 0x494) |= 1;
        *(int *)(p + 0x530) |= 1;
        FUN_00180170(p);
        *(unsigned short *)(p + 0x534) = sp;
        return;
    }
    if (*(unsigned char *)(p + 0x35c) == 1) {
        FUN_00180070(p);
        *(int *)(p + 0x518) = *(int *)(p + 0x364);
        FUN_0012fe90(*(unsigned *)(p + 0xdc), 0);
        *(unsigned char *)(p + 0x28a) = 0;
        v = *(unsigned char *)(p + 0x35d) & 0x7f;
        s0 = *(char **)(p + 0x518);
        if (*(unsigned char *)(p + 0x368) >= 0x70) {
            *(int *)(p + 0x51c) = *(int *)(p + 0x364);
            if (!FUN_0017fdd0(p, *(unsigned char *)(p + 0x35d))) {
                r = FUN_0017fe30(p, 0, *(unsigned char *)(p + 0x368) - 0x70, &sp);
                if (r != -1) {
                    k = (sp & 0xc000) >> 14;
                    switch (k) {
                    case 0: {
                        unsigned id = *(unsigned *)(p + 0xdc);
                        char *t = *(char **)((char *)g_sides[(id & 0xc) >> 2].memberPtr[(id & 0x30) >> 4] + 16);
                        *(short *)(t + 0xf0) = r;
                        FUN_0016abf0(t);
                        break;
                    }
                    case 1:
                        *(short *)(p + 0xf0) = r;
                        FUN_0016b220(p);
                        break;
                    case 2:
                        *(short *)(p + 0xf0) = r;
                        FUN_0016b220(p);
                        break;
                    case 3:
                        *(short *)(p + 0xf0) = r;
                        FUN_0016af30(p);
                        break;
                    }
                }
            } else
                goto L;
        } else {
            if (v >= 0x18 && v < 0x1c) {
                if (*(unsigned char *)(p + 0x8c) & 2)
                    *(unsigned char *)(p + 0x8c) &= 0xfd;
                else
                    *(unsigned char *)(p + 0x8c) |= 2;
                if (*(unsigned short *)(p + 0x5e2) == 0) {
                    *(unsigned short *)(p + 0x5e2) = *(unsigned *)(p + 0xdc) & 0x3f;
                    *(unsigned short *)(p + 0x5e2) |= 0x8000;
                }
                if (*(unsigned char *)(s0 + 0x59c) & 2) {
                    FUN_0014e3f0(*(int *)(s0 + 0x5a4), s0);
                    *(unsigned char *)(s0 + 0x59c) &= 0xe7;
                }
                FUN_001645e0(*(int *)(p + 0xdc), *(unsigned char *)(p + 0x5e4), *(int *)(s0 + 0xdc));
                FUN_001800f0(p);
                *(int *)(p + 0x494) |= 0x200000;
                FUN_00180170(p);
                return;
            }
        }
    L:
        *(unsigned char *)(p + 0x5f0) -= 1;
        FUN_001800f0(p);
        if ((*(unsigned *)(s0 + 0xdc) & 0x8300) && (*(unsigned char *)(p + 0x35d) < 15 || *(unsigned char *)(p + 0x35d) >= 28)) {
            if (FUN_00180230(*(unsigned *)(p + 0x364), p, *(unsigned char *)(p + 0x35d)) == 0)
                *(int *)(p + 0x494) |= 0x80000;
        } else
            *(int *)(p + 0x494) |= 0x100000;
        FUN_00180170(p);
    }
}
