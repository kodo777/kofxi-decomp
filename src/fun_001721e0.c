#define g_padSlots g_padSlots_symbols_h
#include "symbols.h"
#undef g_padSlots

typedef struct Slot1721e0 {
    unsigned short f0;
    char pad[0x220 - 2];
    unsigned short h220, h222;
    char pad2[0x22C - 0x224];
    short h22c;
} Slot1721e0;

typedef struct Ent1721e0 {
    short v;
    char pad[0x8C - 2];
    unsigned char b8c;
    char pad2[0xDC - 0x8D];
    int idDC;
} Ent1721e0;

extern Slot1721e0 g_padSlots[];
extern Ent1721e0 *side_getPointActorByIndex(int);
extern int side_getOpponentIndex(int);
extern int actor_getPadSlot(int);
extern void FUN_00172740(int);
extern void FUN_00172a10(int);

/* pad_updateAllSlots 0x1721E0, 1232 bytes */
/* desc: Updates each input slot's facing flag from the point actors' positions, steps the repeat timers and reads the pads into
 * the slots. */
void pad_updateAllSlots(void)
{
    signed char slot[8];
    unsigned char mask;
    int r;
    Ent1721e0 *e, *o;
    Slot1721e0 *s;
    signed char *p;
    int i, j;

    mask = g_9bdb00 | g_9bdb10;
    for (i = 0; i < 8; i++) slot[i] = -1;
    for (i = 0; i < 4; i++) {
        e = side_getPointActorByIndex(i);
        if (e) {
            r = actor_getPadSlot(e->idDC);
            s = &g_padSlots[r];
            if (!(s->f0 & 0x10)) {
                o = side_getPointActorByIndex(side_getOpponentIndex(i) & 0xff);
                if (e && o) {
                    if (e->v > o->v) s->f0 |= 1;
                    if (e->v < o->v) s->f0 &= 0xfffe;
                    if (e->v == o->v) {
                        if (e->b8c & 2) s->f0 &= 0xfffe;
                        else s->f0 |= 1;
                    }
                } else {
                    s->f0 &= 0xfffe;
                }
            }
            slot[r] = i;
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (g_sides[i].memberPtr[j]) {
                r = actor_getPadSlot((j << 4 & 0x30) | ((i & 3) | (i * 4 & 0xc)) | 0x100);
                p = &slot[r];
                if (*p == -1) {
                    s = &g_padSlots[r];
                    if (!(s->f0 & 0x10)) {
                        e = side_getPointActorByIndex(i);
                        o = side_getPointActorByIndex(side_getOpponentIndex(i) & 0xff);
                        if (e && o) {
                            if (e->v > o->v) s->f0 |= 1;
                            if (e->v < o->v) s->f0 &= 0xfffe;
                            if (e->v == o->v) {
                                if (e->b8c & 2) s->f0 &= 0xfffe;
                                else s->f0 |= 1;
                            }
                        } else {
                            s->f0 &= 0xfffe;
                        }
                        *p = i;
                    }
                }
            }
        }
    }
    if (g_9e9478 & 0xff000000) {
        for (i = 0, s = g_padSlots; i < 2; i++, s++) {
            s->h222++;
            if (s->h222 >= s->h220) {
                s->h222 = 0;
                s->h220 = 8;
            }
        }
        for (i = 0; i < 2; i++) {
            FUN_00172740(i);
            if (slot[i] == -1) {
                slot[i] = i;
                g_padSlots[i].f0 &= 0xfffe;
            }
        }
        for (i = 0; i < 2; i++) {
            g_padSlots[i].h22c = 0;
            FUN_00172a10(i);
        }
    } else {
        for (i = 0; i < 8; i++) {
            g_padSlots[i].h222++;
            if (g_padSlots[i].h222 >= g_padSlots[i].h220) {
                g_padSlots[i].h222 = 0;
                g_padSlots[i].h220 = 8;
            }
            FUN_00172740(i);
            if (slot[i] == -1) {
                slot[i] = i;
                g_padSlots[i].f0 &= 0xfffe;
            }
            g_padSlots[i].h22c = 0;
            if ((mask & (1 << slot[i])) && i < 4) FUN_00172a10(i);
        }
    }
}
