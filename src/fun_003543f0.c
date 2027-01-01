#include "symbols.h"
extern int FUN_00128ef8(void);
extern int actor_isOpponentWithinDistanceX(void *o, int a);
#include "scene.h"
#include "challenge.h"

extern unsigned short g_3d9910[], g_3d9912[], g_3d9930[], g_3d9932[], g_3d9950[], g_3d9952[];
extern void pad_feedSlotCommand(int a, int b, int c, int d);
extern void com_forceGuard(void *o);
extern void practice_updateDummyJump(int a, void *o);
extern void com_startComboOp(int a, void *o);
extern int side_getShiftTarget(void *o, int a);
extern int com_canShiftToPartner(void *o, int a);

typedef struct Obj {
    char pad000[0x1c];
    int i1c;
    char pad020[0xdc - 0x20];
    int id;
    char pad0e0[0x208 - 0xe0];
    int i208;
    char pad20c[0x214 - 0x20c];
    int i214;
    char pad218[0x228 - 0x218];
    short s228;
    char pad22a[0x23c - 0x22a];
    unsigned int f23c;
    char pad240[0x24c - 0x240];
    short s24c;
    char pad24e[0x494 - 0x24e];
    unsigned int f494;
} Obj;

/* challenge_updateDummy 0x3543F0, 1968 bytes */
/* desc: In game mode 7, drives the computer side with the scripted behaviour of the current challenge and returns 0 when normal AI
 * must not run. */
int challenge_updateDummy(Obj *o)
{
    int s0;
    unsigned r;
    int i;

    if (g_gameMode != 7) {
        return 1;
    }
    s0 = actor_getPadSlot(o->id);
    switch (g_challenge.w18) {
    case 0:
        break;
    case 1:
        return 0;
    case 2:
        if (!(o->f23c & 1)) {
            if (o->i1c < 0) {
                o->f23c |= 1;
                pad_feedSlotCommand(s0, 0, 0x300, 1);
            }
        }
        o->i208 = 0;
        if (!(g_9bda70 & 3)) {
            o->f23c &= ~1;
        }
        return 0;
    case 3:
        if (actor_isOpponentWithinDistanceX(o, 40)) {
            if (g_9bda70 & 0x7f) {
                if (FUN_00128ef8() % 16 == 0) {
                    o->f23c |= 0x20000;
                    o->s24c = 0;
                    o->s228 = 0;
                    pad_feedSlotCommand(s0, 0, 0, 1);
                    r = (int)(2.0 * FUN_00128ef8() / 2147483648.0);
                    if (r) {
                        pad_feedSlotCommand(s0, 4, 1024, 1);
                    } else {
                        pad_feedSlotCommand(s0, 4, 2048, 1);
                    }
                }
            }
        }
        return 0;
    case 4:
        if (g_9bda70 & 0x1f) {
            if (FUN_00128ef8() % 16 == 0) {
                pad_feedSlotCommand(s0, 0, 256, 1);
                o->i214 = 1;
                practice_updateDummyJump(10, o);
                r = (int)(4.0 * FUN_00128ef8() / 2147483648.0);
                switch (r) {
                case 0:
                    pad_feedSlotCommand(s0, 0, 256, 1);
                    break;
                case 1:
                    pad_feedSlotCommand(s0, 0, 1024, 1);
                    break;
                case 2:
                    pad_feedSlotCommand(s0, 0, 512, 1);
                    break;
                case 3:
                    pad_feedSlotCommand(s0, 0, 2048, 1);
                    break;
                }
                return 0;
            }
        }
        break;
    case 5:
        com_forceGuard(o);
        o->i208 = 0;
        return 0;
    case 6:
        com_forceGuard(o);
        if (!(g_challenge.flags & 0x40000)) {
            if (o->f494 & 0x400) {
                o->i214 = 1;
                com_startComboOp(8, o);
            }
            o->i208 = 0;
        } else if (!(o->f494 & 0x400)) {
            g_challenge.flags &= ~0x40000;
        }
        return 0;
    case 8:
        if (g_9bda70 & 0x1f) {
            pad_feedSlotCommand(s0, 8, 0, 1);
            return 0;
        }
        i = g_9e9720 ^ 1;
        if (*(int *)((char *)&g_sides[0].w100[0] + i * 0x248) == 0) {
            if (*(int *)((char *)&g_sides[0].w100[1] + i * 0x248) == 0) {
                r = (int)(6.0 * FUN_00128ef8() / 2147483648.0);
                pad_feedSlotCommand(s0, g_3d9910[r * 2], g_3d9912[r * 2], 1);
            }
        }
        return 0;
    case 9:
        if (g_9bda70 & 0x3f) {
            i = g_9e9720 ^ 1;
            if (*(int *)((char *)&g_sides[0].w100[0] + i * 0x248) == 0 &&
                *(int *)((char *)&g_sides[0].w100[1] + i * 0x248) == 0 && g_9bda60.seconds > 1) {
                pad_feedSlotCommand(s0, 54, 4096, 1);
            }
        }
        return 0;
    case 13:
        if (g_9bda70 & 0x7f) {
            pad_feedSlotCommand(s0, 38, 4096, 1);
        }
        return 0;
    case 11:
        return 0;
    case 12:
        if (g_9bda70 & 0x1f) {
            return 0;
        }
        r = (int)(2.0 * FUN_00128ef8() / 2147483648.0);
        if (r) {
            r = (int)(8.0 * FUN_00128ef8() / 2147483648.0);
            pad_feedSlotCommand(s0, g_3d9930[r * 2], g_3d9932[r * 2], 1);
        } else {
            r = (int)(2.0 * FUN_00128ef8() / 2147483648.0);
            pad_feedSlotCommand(s0, g_3d9950[r * 2], g_3d9952[r * 2], 1);
        }
        return 0;
    case 7:
        if (o->f494 & 1) {
        if (g_9bda70 & 1) {
            if ((unsigned char)side_getShiftTarget(o, 0) == 0xff) {
                return 0;
            }
            if (com_canShiftToPartner(o, 0)) {
                o->i214 = 1;
                com_startComboOp(9, o);
            }
        } else {
            if ((unsigned char)side_getShiftTarget(o, 1) == 0xff) {
                return 0;
            }
            if (com_canShiftToPartner(o, 1)) {
                o->i214 = 1;
                com_startComboOp(10, o);
            }
        }
        }
        return 0;
    case 10:
        if ((*(int *)&g_challenge.w24) > 0) {
            pad_feedSlotCommand(s0, 8, 0, 1);
            (*(int *)&g_challenge.w24) = (*(int *)&g_challenge.w24) - 1;
            return 0;
        }
        g_challenge.w18 = 0;
        break;
    default:
        break;
    }
    return 1;
}
