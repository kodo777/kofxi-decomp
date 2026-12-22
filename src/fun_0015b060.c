#include "symbols.h"
#include "camera.h"

typedef struct T15B060 {
    short f0;
    short f2;
    float f4;
    unsigned char b8;
    char pad9[0x8c - 9];
    unsigned char b8c;
    char pad8d[0x9c - 0x8d];
    char name[0xdc - 0x9c];
    unsigned dc;
    char pade0[0xea - 0xe0];
    unsigned short ea;
    char padec[0xf2 - 0xec];
    unsigned short f2f;
    char padf4[0x266 - 0xf4];
    short f266;
    char f268[0x5e0 - 0x268];
    short f5e0;
    char pad5e2[6];
    void *f5e8;
} T15B060;

extern Task *fx_createEffectTask(Task *, int, void *, short, short, void *);
extern void actor_requestSpriteAnim(unsigned short, void *);
extern void gfx_initSpriteWorkWithData(void *, void *, void *);
extern void *charRes_get(int);
extern void fx_deleteTask(void *);
extern char s_3636e8[];
extern char D_35EBB8[];

/* FUN_0015b060 0x15B060, 496 bytes */
Task *FUN_0015b060(int a0, Task *o)
{
    Task *r[4];
    int i;
    T15B060 *s = ((T15B060 *)o->work);
    T15B060 *t;
    unsigned d;
    int a = (a0 & 0xff) + 6;
    short x =g_cam.scrollX + 320;
    short y = g_cam.scrollY.v + 230;
    for (i = 0; i < 4; i++) {
        r[i] = fx_createEffectTask(o, 0, fx_scriptTask, 0, 0, 0);
        if (r[i]) {
            t = ((T15B060 *)r[i]->work);
            t->ea = 0x31;
            gfx_initSpriteWorkWithData(t->name, s_3636e8, charRes_get(0x31));
            actor_requestSpriteAnim(a,t->f268);
            d = s->dc & 0x3f;
            t->dc = d;
            d |= 0x10000;
            t->dc = d;
            t->f5e8 = D_35EBB8;
            t->b8c = s->b8c;
            t->f0 = x;
            t->f2 = y;
            t->f2f = 0xffff;
            t->f5e0 = 0;
            t->b8 = 10;
            t->f4 = gfx_nextObjDepth(t->dc, t->b8);
            fx_setScreenColor(0);
            t->f266 = 60;
        } else {
            while (i > 0) {
                fx_deleteTask(r[i]);
                i--;
            }
            return 0;
        }
        if (t->b8c & 2)
            x -= 84;
        else
            x += 84;
        y += 256;
    }
    return r[0];
}
