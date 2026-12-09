#include "symbols.h"

extern void actor_resetContactState(char *p);
extern void actor_applyActivationFlags(char *p);
extern void actor_clearContactRequests(char *p);
extern void actor_markAttackContact(Actor *p);
extern int actor_isActivationUsable(unsigned a, char *p, unsigned char c);
extern short actor_applyAttackEntry(char *obj, int unused, int idx, unsigned short *out);
extern int FUN_0017fdd0(char *p, int c);
extern void side_setContactClass(char *p);
extern void FUN_0012fe90(unsigned x, int a);
extern void actor_startPartnerAnim(char *p);
extern void bullet_startPendingAttackAnim(char *p);
extern void FUN_0014e3f0(int, char *);
extern void bullet_transferToSide(int a, int b, int c);

/* bullet_handleContact 0x163E80, 816 bytes */
/* desc: Processes a command-controlled bullet's pending contact requests, including transfer to the other side. */
void bullet_handleContact(char *p)
{
    unsigned short sp;
    short r;
    int k;
    char *s0;
    unsigned short v;

    sp = 0;
    if (*(unsigned char *)(p + 0x35c) == 1)
        side_setContactClass(p);
    if (*(unsigned char *)(p + 0x36c) == 1) {
        actor_resetContactState(p);
        *(int *)(p + 0x518) = *(int *)(p + 0x374);
        actor_applyActivationFlags(p);
        *(unsigned char *)(p + 0x5f0) -= 1;
        *(int *)(p + 0x494) |= 1;
        *(int *)(p + 0x530) |= 1;
        actor_clearContactRequests(p);
        *(unsigned short *)(p + 0x534) = sp;
        return;
    }
    if (*(unsigned char *)(p + 0x35c) == 1) {
        actor_resetContactState(p);
        *(int *)(p + 0x518) = *(int *)(p + 0x364);
        FUN_0012fe90(*(unsigned *)(p + 0xdc), 0);
        *(unsigned char *)(p + 0x28a) = 0;
        v = *(unsigned char *)(p + 0x35d) & 0x7f;
        s0 = *(char **)(p + 0x518);
        if (*(unsigned char *)(p + 0x368) >= 0x70) {
            *(int *)(p + 0x51c) = *(int *)(p + 0x364);
            switch (FUN_0017fdd0(p, *(unsigned char *)(p + 0x35d))) {
            case 0:
                r = actor_applyAttackEntry(p, 0, *(unsigned char *)(p + 0x368) - 0x70, &sp);
                if (r != -1) {
                    k = (sp & 0xc000) >> 14;
                    switch (k) {
                    case 0: {
                        unsigned id = *(unsigned *)(p + 0xdc);
                        char *t = *(char **)((char *)g_sides[(id & 0xc) >> 2].memberPtr[(id & 0x30) >> 4] + 16);
                        *(short *)(t + 0xf0) = r;
                        actor_startPartnerAnim(t);
                        break;
                    }
                    case 1:
                        *(short *)(p + 0xf0) = r;
                        bullet_startPendingAttackAnim(p);
                        break;
                    case 2:
                        *(short *)(p + 0xf0) = r;
                        bullet_startPendingAttackAnim(p);
                        break;
                    case 3:
                        *(short *)(p + 0xf0) = r;
                        actor_startExtraAnim((Actor *)(p));
                        break;
                    }
                }
                break;
            }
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
                bullet_transferToSide(*(int *)(p + 0xdc), *(unsigned char *)(p + 0x5e4), *(int *)(s0 + 0xdc));
                actor_markAttackContact((Actor *)p);
                *(int *)(p + 0x494) |= 0x200000;
                actor_clearContactRequests(p);
                return;
            }
        }
        *(unsigned char *)(p + 0x5f0) -= 1;
        actor_markAttackContact((Actor *)p);
        if ((*(unsigned *)(s0 + 0xdc) & 0x8300) && (*(unsigned char *)(p + 0x35d) < 15 || *(unsigned char *)(p + 0x35d) >= 28)) {
            if (actor_isActivationUsable(*(unsigned *)(p + 0x364), p, *(unsigned char *)(p + 0x35d)) == 0)
                *(int *)(p + 0x494) |= 0x80000;
        } else
            *(int *)(p + 0x494) |= 0x100000;
        actor_clearContactRequests(p);
    }
}
