/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define fx_scriptTask fx_scriptTask_shared_h
#define gfx_nextObjDepth gfx_nextObjDepth_shared_h
#include "symbols.h"
#include "actor.h"
#include "camera.h"
#undef fx_scriptTask
#undef gfx_nextObjDepth
Task *fx_createEffectTask(Task *parent, int a, void *fn, int b, int c, int d);

typedef struct {
    int i00;
    int i04;
    int i08;
    unsigned short h0c;
    char unk14[8];
    unsigned char b16;
    char unk23[2];
    unsigned char b19;
    char unk26[2];
} Motst15b250;
typedef struct {
    unsigned short code;
    char unk2[2];
    int a;
    short b;
    short c;
} Cmdq15b250;
typedef struct {
    char unk0[5];
    unsigned char b05;
    char unk6[4];
} Hb1015b250;
struct Hold15b250 {
    char unk0[16];
    void *work;
    char unk20[8];
    Task *task;
};
void actor_requestSpriteAnim(unsigned short n, Motst15b250 *st);
void fx_scriptTask(Task *t);
void fx_deleteTask(Task *t);
extern char s_3636e8[];
extern unsigned char D_35EBC0[];
void *charRes_get(unsigned short ch);
void gfx_initSpriteWorkWithData(void *a, void *b, void *c);
float gfx_nextObjDepth(unsigned int fl, unsigned char row);
extern unsigned char D_35EBC0[2];

/* FUN_0015b250 0x15B250, 544 bytes */
/* desc: Effect script op: two effect tasks at the screen centre (camera + 320, 230) with sprite resource 49, animation k + 8, depth
 * layer 10 and the side bit of the parent; returns the first task (0 if one cannot be created). */
Task *FUN_0015b250(unsigned char k, Task *t, unsigned char *p)
{
    Task *n;
    Task *n2;
    Actor *f;
    Actor *w;
    short x;
    short y;

    f = t->work;
    x = g_cam.scrollX + 320;
    y = g_cam.scrollY.v + 230;
    n = fx_createEffectTask(t, 0, fx_scriptTask, 0, 0, 0);
    if (n) {
        w = n->work;
        w->charId = 49;
        gfx_initSpriteWorkWithData((void *)((char *)w + 0x9C), s_3636e8, charRes_get(49));
        actor_requestSpriteAnim(k + 8, (void *)((char *)w + 0x268));
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->fxScriptPtr = D_35EBC0;
        w->flipFlags = f->flipFlags;
        w->posX = x;
        w->posY = y;
        w->jumpAnimId = 0xFFFF;
        w->releaseFlags = 0;
        w->b008 = 10;
        w->drawDepth = gfx_nextObjDepth(w->id, w->b008);
        w->effectTimer = 300;
    } else {
        return 0;
    }
    n2 = fx_createEffectTask(t, 0, fx_scriptTask, 0, 0, 0);
    if (n2) {
        w = n2->work;
        w->charId = 49;
        gfx_initSpriteWorkWithData((void *)((char *)w + 0x9C), s_3636e8, charRes_get(49));
        actor_requestSpriteAnim(k + 8, (void *)((char *)w + 0x268));
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->fxScriptPtr = D_35EBC0;
        w->flipFlags = f->flipFlags;
        w->posX = x;
        w->posY = y - 512;
        w->jumpAnimId = 0xFFFF;
        w->releaseFlags = 0;
        w->b008 = 10;
        w->drawDepth = gfx_nextObjDepth(w->id, w->b008);
        w->effectTimer = 300;
    } else {
        fx_deleteTask(n);
        return 0;
    }
    return n;
}
