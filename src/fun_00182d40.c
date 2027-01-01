#include "symbols.h"
#include "challenge.h"

extern int actor_getOpponentSide(int);
extern void array_setS16(short *arr, int idx, short val);
extern void actor_resetMoveState(void *);
extern void actor_resetContactState(void *);
extern void actor_loadBranchEntry(Actor *, int);
extern int actor_runBranchCallbacks(void *, int);

typedef struct A182D40 {
    char pad0[2];
    short s2;
    char pad4[0x8c - 4];
    unsigned char b8c;
    char pad8d[0xdc - 0x8d];
    unsigned int id;
    char pade0[0xf2 - 0xe0];
    unsigned short f2;
    char padf4[2];
    unsigned char f6;
    char padf7[0x28c - 0xf7];
    short a28c[3];
    unsigned short h292;
    char pad294[0x39a - 0x294];
    short h39a;
    char pad39c[0x490 - 0x39c];
    unsigned int f490, f494, f498, f49c;
    char pad4a0[0x4ba - 0x4a0];
    short h4ba;
    short h4bc;
    char pad4be[0x4f0 - 0x4be];
    unsigned char b4f0;
    char pad4f1[0x50c - 0x4f1];
    unsigned short h50c;
    short *p510;
    signed char b514;
    char pad515[3];
    int i518, i51c;
    char pad520[0x530 - 0x520];
    unsigned int f530;
    int pad534;
    volatile unsigned int f538;
    char pad53c[0x57f - 0x53c];
    unsigned char b57f;
    char pad580[2];
    short h582;
} A182D40;

/* actor_stepBranchScript 0x182D40, 1536 bytes */
/* desc: Advances the actor's branch script when one of its branch callbacks succeeds, and on the end entry queues the follow-up
 * move (recovery, KO and dizzy cases included). */
void actor_stepBranchScript(A182D40 *o, int mode)
{
    unsigned int t;
    unsigned int w = o->f538;
    if (w & 0x8000)
        return;
    if (o->f530 & 0x80000000) {
        if (!(mode & 0xff))
            o->f530 &= 0x7fffffff;
        return;
    }
    if (o->b514 == 1) {
        o->f538 = w & 0xffff7fff;
    } else if (actor_runBranchCallbacks(o, mode)) {
        if (!(o->b4f0 & 0x80) && o->s2 >= 672) {
            t = o->f498;
            if (t & 0x400) {
                o->f2 = 293;
                o->h50c = o->f2;
                actor_resetMoveState(o);
                array_setS16(o->a28c, 1, 0);
                o->f498 &= ~0xC00;
                if (g_gameMode == 7 && ((o->id & 0xC) >> 2) == g_9e9720)
                    g_challenge.w0c |= 0x04000000;
                return;
            } else if (t & 0x800) {
                o->f2 = 294;
                o->h50c = o->f2;
                actor_resetMoveState(o);
                array_setS16(o->a28c, 1, 0);
                o->f498 &= ~0xC00;
                if (g_gameMode == 7 && ((o->id & 0xC) >> 2) == g_9e9720)
                    g_challenge.w0c |= 0x04000000;
                return;
            }
        }
        actor_loadBranchEntry((Actor *)o, 0);
        if (((o->f538 & 0xF0000) >> 16) - 6 < 2) {
            if (o->h292 == 5)
                fx_runCommand(0x31, side_getMemberTask(o->id), 0, 0);
            array_setS16(o->a28c, 1, 0);
        }
    }
    if (o->f538 & 0x8000) {
        o->b514 = 1;
        if (o->b4f0 & 0x80) {
            g_sides[actor_getOpponentSide(o->id) & 0xff].b07 = 0;
            o->f2 = o->p510[1];
            o->f49c &= 0xFFFDFFFF;
            o->i518 = 0;
            o->i51c = 0;
            o->h50c = o->f2;
            if (o->f2 >= 299 && o->f2 < 302) {
                if (o->b57f != 0xff) {
                    o->f6 = 9;
                    o->b57f = 0xff;
                } else {
                    o->f2 = 0xffff;
                }
                array_setS16(o->a28c, 1, 0);
            }
            if (o->f538 & 2)
                o->f530 |= 0x40000;
            if (o->f538 & 8)
                o->f530 |= 0x80000;
        } else {
            o->f2 = o->p510[0];
            o->h50c = o->f2;
            if (o->f538 & 1)
                o->f530 |= 0x40000;
            if (o->f538 & 4)
                o->f530 |= 0x80000;
        }
        if ((unsigned)(o->f2 - 297) < 2) {
            array_setS16(o->a28c, 1, 0);
            g_sides[actor_getOpponentSide(o->id) & 0xff].b07 = 0;
            o->b8c &= 0x7f;
            if (o->f490 & 0x2000) {
                o->f2 = 0x142;
                o->h50c = o->f2;
            }
        } else if (o->f2 == 0 || o->f2 == 5) {
            array_setS16(o->a28c, 1, 0);
            o->b8c &= 0x7f;
            actor_resetContactState(o);
            if (((o->id & 0x30) >> 4) != g_sides[(o->id & 0xC) >> 2].b28) {
                o->f6 = 4;
                o->f2 = 0x42;
                o->h50c = o->f2;
                if (o->b4f0 & 0x40) {
                    g_sides[((o->id & 0xC) >> 2)].member[((o->id & 0x30) >> 4)].stunGauge = 1;
                    o->h4ba = 0;
                    o->h4bc = 0;
                    o->h582 = 0;
                    o->b4f0 &= 0xbf;
                    o->f494 &= ~0x180;
                }
            } else {
                if (g_1d4d918 & 0x10100) {
                    g_sides[(o->id & 0xC) >> 2].member[(o->id & 0x30) >> 4].stunGauge = 1;
                    o->h4ba = 0;
                    o->h4bc = 0;
                    o->h582 = 0;
                    o->b4f0 &= 0xbf;
                    o->f494 &= ~0x180;
                } else if (o->f494 & 0x100) {
                    o->f2 = 0x128;
                    o->h50c = o->f2;
                    o->f494 |= 0x80;
                    o->h39a = 0;
                } else if (o->f494 & 0x80) {
                    o->f494 &= ~0x80;
                }
            }
        }
    }
}
