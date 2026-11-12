/* NON-MATCHING best attempt: best 98.4%: only the 0x507 byte differs; ours hoists addiu a0,s1,0x507 (used for lbu and the later sb 0xFF) where target addresses 0x507(s1) directly and fills the bnezl delay slot with li 1. Tried: if/else, switch (91.8%), local t, V507 struct view, k local for side index */
#include "symbols.h"
#include "actor.h"
#include "scene.h"

extern void FUN_0016b500(void *);
extern int actor_getSide(int);
extern void FUN_00189760(int, int, int, int, int);
extern void FUN_0017ec50(void *, int);
extern void FUN_00141b90(void *);

typedef struct { char a[0x248]; } Row;
typedef struct { char pad[0x507]; unsigned char b; } V507;

/* FUN_0016e550 0x16E550, 448 bytes */
void FUN_0016e550(int *arg)
{
    Actor *obj = (Actor *)arg[4];
    int i;
    int k;
    unsigned char t;
    FUN_0016b500(obj);
    obj->state = obj->state & 0x80804001;
    k = (obj->id & 0xC) >> 2;
    *(short *)&((Row *)((char *)g_sides + 0x2e))[k] = 1200;
    obj->state |= 0x4000;
    FUN_00189760(0xF300, 0, 0xC00, 0xF600, (int)obj);
    obj->b8c |= 0x3C;
    obj->h3a4 |= 0x80;
    obj->flags270 &= 0x600;
    i = actor_getSide(obj->id) & 0xff;
    g_sides[i].b07 = 0;
    obj->flags270 |= 0x4000;
    FUN_0017ec50(obj, i);
    obj->flags498 &= 0xFFFE7FFF;
    t = ((V507 *)obj)->b;
    if (t == 0) {
        obj->flags498 |= 0x8000;
    } else if (t == 1) {
        obj->flags498 |= 0x10000;
    }
    ((V507 *)obj)->b = 0xFF;
    (*(unsigned short *)&((Row *)((char *)g_sides + 0x1a))[k])++;
    ((short *)&((Row *)((char *)g_sides + 0x30))[(obj->id & 0xC) >> 2])[(obj->id & 0x30) >> 4] = 1200;
    *(short *)((char *)obj + 0x4d4) = 0;
    FUN_00141b90(obj);
}
