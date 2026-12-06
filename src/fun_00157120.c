#include "symbols.h"
#include "camera.h"

typedef struct PEnt {
    char p0[0xdc];
    unsigned int f_dc;
    char p1[0xec - 0xe0];
    unsigned short h_ec;
    char p2[0x270 - 0xee];
    unsigned int f_270;
    char p3[0x281 - 0x274];
    unsigned char b_281;
    char p4[0x494 - 0x282];
    unsigned int f_494;
    unsigned int f_498;
    char p5[0x4f0 - 0x49c];
    unsigned char b_4f0;
} PEnt;

typedef struct PObj {
    short x, y;
    char p0[0x266 - 4];
    unsigned short cnt;
    char w268[0x270 - 0x268];
    unsigned int f_270;
    char p3[0x518 - 0x274];
    PEnt *tgt;
    char p4[0x5dc - 0x51c];
    Task *c5dc;           /* 0x5DC the paired BULLET task (Actor.bulletTask); its arg is the parent task */
    char p5[0x5ec - 0x5e0];
    short ox, oy;
} PObj;

extern int actor_isAnimEnd(void *);
extern void bullet_placeAtOwner(void *, void *);
extern int side_getOpponentIndex(int);
extern PEnt *side_getPointActorByIndex(int);
extern short g_9bda60;

/* fx_opWaitConditions 0x157120, 832 bytes */
/* desc: script op: 16-bit mask of conditions and per-tick actions, advances when an end condition holds */
int fx_opWaitConditions(unsigned char *a, PObj *obj)
{
    unsigned int flags;
    int i;
    PEnt *s2;
    PEnt *s0;
    int r;

    s2 = ((PEnt *)((Task *)obj->c5dc->arg)->work);
    flags = (unsigned short)((unsigned short)(a[1] << 8) | a[0]);
    if (flags & 0x1000) {
        r = side_getOpponentIndex((s2->f_dc & 0xc) >> 2);
        pad_clearSlotFlags(r & 0xff, 6);
    }
    for (i = 0; i < 16; i++) {
        if (!(flags & (1 << i)))
            continue;
        switch (i) {
        case 0:
            if (actor_isAnimEnd(obj->w268))
                return 3;
            break;
        case 1:
            if (actor_isAnimEnd(obj->w268)) {
                g_sideWork[(s2->f_dc & 0xc) >> 2].i04 = 0;
                return 3;
            }
            break;
        case 2:
            if (s2->f_270 & 0x10)
                return 3;
            break;
        case 3:
            if (obj->f_270 & 0x10)
                break;
            if (s2->f_270 & 0x20)
                return 3;
            break;
        case 4:
            if (s2->f_498 & 0x20)
                return 3;
            break;
        case 5:
            if (side_getPointActorByIndex((s2->f_dc & 0xc) >> 2)->f_494 & 1)
                return 3;
            break;
        case 6:
            if (s2->b_281 & 0x80)
                return 3;
            break;
        case 7:
            if (g_9bda60 == 0)
                return 3;
            if (s2->b_4f0 & 0x80)
                return 3;
            break;
        case 8:
            if (obj->f_270 & 0x49200)
                break;
            obj->cnt--;
            if (obj->cnt > 0)
                break;
            obj->f_270 &= ~0x4000;
            return 3;
        case 9:
            bullet_placeAtOwner(obj, s2);
            break;
        case 10:
            s0 = obj->tgt;
            bullet_placeAtOwner(obj, s0);
            if (s0->h_ec == 0x57)
                obj->f_270 |= 4;
            else
                obj->f_270 &= ~4;
            if (s0->b_4f0 & 0x80) {
                if (flags & 0x80)
                    return 3;
            }
            break;
        case 11:
            obj->x = g_cam.scrollX + obj->ox;
            obj->y = g_cam.scrollY.v + obj->oy;
            break;
        case 12: {
            unsigned int v = obj->tgt->f_dc;
            int a0 = (v & 0xc) >> 2;
            int a1 = (v & 0x30) >> 4;
            if (a1 == g_sides[a0].b28)
                pad_setSlotFlags(a0, 6);
            break;
        }
        }
    }
    return 0x80;
}
