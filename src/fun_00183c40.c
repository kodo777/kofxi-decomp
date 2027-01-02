#include "symbols.h"
#include "scene.h"
#include "settings.h"
#include "challenge.h"

typedef struct Act {
    char           pad000[0xdc];
    unsigned int   id;          /* 0xDC */
    char           pad0e0[0xec - 0xe0];
    unsigned short hEC;
    unsigned short hEE;
    unsigned short hF0;
    char           pad0f2[0x268 - 0xf2];
    char           f268[8];
    unsigned int   flags270;
    char           pad274[0x494 - 0x274];
    unsigned int   flags494;
    unsigned int   flags498;
    unsigned int   flags49c;
    char           pad4a0[0x4f1 - 0x4a0];
    signed char    b4f1, b4f2, b4f3, b4f4;
    char           pad4f5[0x534 - 0x4f5];
    unsigned short h534;
} Act;
extern unsigned char pad_getSlotInput(int a, int b);
extern int actor_isAnimEnd(void *p);
extern void actor_recordLinkedPair(Act *a, int b);
extern void actor_startPartnerAnim(Act *a);
extern unsigned short side_getH12(int a);
extern int actor_getIncomingGuardClass(Act *a, int side);
extern int com_isAnyAttackInRange(Act *a, int side);

/* actor_updateGuardInputs 0x183C40, 2208 bytes */
/* desc: Per frame, for both sides, reads each member's direction input against incoming attacks and picks guard-related moves and
 * timers. */
void actor_updateGuardInputs(void)
{
    unsigned short A[2][16] = {
        { 0, 8, 4, 0xffff, 2, 10, 4, 0xffff, 1, 9, 4, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff },
        { 6, 8, 5, 0xffff, 2, 10, 5, 0xffff, 1, 9, 5, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff }
    };
    unsigned short T[8][8] = {
        { 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e },
        { 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36 },
        { 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36 },
        { 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36 },
        { 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e },
        { 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36 },
        { 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36 },
        { 0x2f, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36 }
    };
    int g;
    int i;
    int k;
    Side *sd;
    Act *s3;
    unsigned short s1;
    unsigned char s2;
    unsigned char s0;
    int mode;
    char *q;
    char *p;

    for (g = 0; g < 2; g++) {
        sd = &g_sides[g];
        for (i = 0; i < 2; i++) {
            if (g == i) {
                continue;
            }
            k = 0;
            p = (char *)sd;
            for (; k < 3; k++, p += 4) {
                int *o = *(int **)(p + 0x78);
                if (o == 0) {
                    continue;
                }
                s3 = (Act *)o[4];
                q = s3->f268;
                {
                    int v = actor_getPadSlot(s3->id);
                    s1 = (s3->flags49c & 0x08000100) ? 0 : pad_getSlotInput(v, 1);
                }
                if (s1 == 6) {
                    s2 = 2;
                } else if (s1 == 4) {
                    s2 = 1;
                } else {
                    s2 = 0;
                }
                s0 = actor_getIncomingGuardClass(s3, i);
                mode = actor_getAnimGroup(s3);
                if (mode == 4) {
                    if (com_isAnyAttackInRange(s3, i)) {
                        if (s2 == 1) {
                            s3->hF0 = T[s0][0];
                        } else if (s2 == 2) {
                            s3->hF0 = T[s0][4];
                        }
                    }
                } else if (mode == 2) {
                    s3->h534 = 0;
                    actor_recordLinkedPair(s3, s3->h534);
                    s3->b4f4--;
                    if (s3->b4f4 < 0) {
                        s3->flags494 &= 0xffff7fff;
                        s3->b4f4 = -1;
                    }
                    if (!(s3->flags270 & 0x49200)) {
                        if (!(s3->flags494 & 0x8000000)) {
                            s3->b4f3--;
                        }
                        s3->b4f2--;
                        s3->b4f1--;
                        if (s3->b4f2 < 0) {
                            s3->flags494 &= ~0x4000;
                            s3->b4f2 = -1;
                        }
                        if (s3->b4f1 < 0) {
                            s3->flags494 &= ~0x2000;
                            s3->b4f1 = -1;
                        }
                    }
                    if (s3->b4f3 < 0) {
                        if (s2 == 1) {
                            s3->hF0 = T[s0][1];
                        } else if (s2 == 2) {
                            s3->hF0 = T[s0][5];
                        } else {
                            s3->hF0 = T[s0][1];
                        }
                    } else {
                        if (s2 == 1 && s3->hEC != T[s0][2]) {
                            s3->hF0 = T[s0][2];
                        } else if (s2 == 2 && s3->hEC != T[s0][6]) {
                            s3->hF0 = T[s0][6];
                        }
                    }
                } else if (mode == 0) {
                    if (actor_isAnimEnd(q)) {
                        if (s2 == 1) {
                            if (!com_isAnyAttackInRange(s3, i)) {
                                s3->hF0 = T[s0][3];
                            } else {
                                s3->hF0 = T[s0][1];
                            }
                        } else if (s2 == 2) {
                            if (!com_isAnyAttackInRange(s3, i)) {
                                s3->hF0 = T[s0][7];
                            } else {
                                s3->hF0 = T[s0][5];
                            }
                        } else {
                            s3->hF0 = 0;
                        }
                    } else {
                        if (s2 == 1 && s3->hEC != T[s0][0]) {
                            s3->hF0 = T[s0][0];
                        } else if (s2 == 2 && s3->hEC != T[s0][4]) {
                            s3->hF0 = T[s0][4];
                        } else if (s2 == 0) {
                            s3->hF0 = 0;
                        }
                    }
                } else if (mode == 1) {
                    if (!com_isAnyAttackInRange(s3, i)) {
                        if (s2 == 1 && s3->hEC != T[s0][3]) {
                            s3->hF0 = T[s0][3];
                        } else if (s2 == 2 && s3->hEC != T[s0][7]) {
                            s3->hF0 = T[s0][7];
                        } else if (s2 == 0) {
                            s3->hF0 = 0;
                        }
                    } else {
                        if (s2 == 1 && s3->hEC != T[s0][1]) {
                            s3->hF0 = T[s0][1];
                        } else if (s2 == 2 && s3->hEC != T[s0][5]) {
                            s3->hF0 = T[s0][5];
                        } else if (s2 == 0) {
                            s3->hF0 = 0;
                        }
                    }
                } else if (mode == 3) {
                    if (actor_isAnimEnd(s3->f268)) {
                        if (com_isAnyAttackInRange(s3, i)) {
                            if (s2 == 1) {
                                s3->hF0 = T[s0][0];
                            } else if (s2 == 2) {
                                s3->hF0 = T[s0][4];
                            } else {
                                s3->hF0 = 0;
                            }
                        } else {
                            if (s2 == 1) {
                                if (g_gameMode == 7 && (g_challenge.b44 & 1) && ((s3->id & 0xc) >> 2) == g_9e9720) {
                                    s3->hF0 = 0;
                                } else {
                                    s3->hF0 = A[0][s1 & 0xf];
                                }
                            } else if (s2 == 2) {
                                if (g_gameMode == 7 && (g_challenge.b44 & 1) && ((s3->id & 0xc) >> 2) == g_9e9720) {
                                    s3->hF0 = 0;
                                } else {
                                    s3->hF0 = A[1][s1 & 0xf];
                                }
                            } else {
                                s3->hF0 = 0;
                            }
                        }
                    } else if (com_isAnyAttackInRange(s3, i)) {
                        if (s2 == 1 && s3->hEC != T[s0][3]) {
                            s3->hF0 = T[s0][0];
                        } else if (s2 == 2 && s3->hEC != T[s0][7]) {
                            s3->hF0 = T[s0][4];
                        }
                    }
                }
                if (s3->hF0 != 0xffff && !(side_getH12(s3->id) & 0x2020)) {
                    actor_startPartnerAnim(s3);
                    if (g_settings.arcadeMode == 0) {
                        s3->flags270 &= ~0x200;
                    }
                }
            }
        }
    }
}
