/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define fx_scriptTask fx_scriptTask_shared_h
#define gfx_nextObjDepth gfx_nextObjDepth_shared_h
#include "symbols.h"
#include "actor.h"
#undef fx_scriptTask
#undef gfx_nextObjDepth
Task *fx_createEffectTask(Task *parent, int a, void *fn, int b, int c, int d);

#define VA_ARG(ap, T) (*(T *)((ap += 8) - 8))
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
} Motst15a2b0;
typedef struct {
    unsigned short code;
    char unk2[2];
    int a;
    short b;
    short c;
} Cmdq15a2b0;
typedef struct {
    char unk0[5];
    unsigned char b05;
    char unk6[4];
} Hb1015a2b0;
struct Hold15a2b0 {
    char unk0[16];
    void *work;
    char unk20[8];
    Task *task;
};
void actor_requestSpriteAnim(unsigned short n, Motst15a2b0 *st);
void fx_scriptTask(Task *t);
void fx_deleteTask(Task *t);
void fx_addFollowObject(Task *n, short x, short y);
extern int fx_applyFacingOffset(Actor *o, short *x, short *y);
extern unsigned char g_35e9e8[];
void FUN_0014e3f0(int n, Actor *o);
extern char s_3636e8[];
void *charRes_get(unsigned short ch);
void gfx_initSpriteWorkWithData(void *a, void *b, void *c);
float gfx_nextObjDepth(unsigned int fl, unsigned char row);
extern unsigned char g_35e9e8[10];

/* FUN_0015a2b0 0x15A2B0, 752 bytes */
/* desc: Effect script op: reads an x/y offset from the script, places two effect tasks at the parent (facing applied), animations by k,
 * depth layer 9, clears the screen colour; plays sound (k - 23) unless the parent has b59c bit 4; both follow the parent. Returns the first task. */
Task *FUN_0015a2b0(unsigned char k, Task *t, unsigned char *p)
{
    Task *n1;
    Task *n2;
    Actor *f;
    Actor *w;
    short x0;
    short y0;
    short sx;
    short sy;
    int u0;

    f = t->work;
    x0 = VA_ARG(p, short);
    y0 = VA_ARG(p, short);
    sx = x0;
    sy = y0;
    if (!fx_applyFacingOffset(f, &x0, &y0)) {
        return 0;
    }
    n1 = fx_createEffectTask(t, 0, fx_scriptTask, 0, 0, 0);
    if (n1) {
        w = n1->work;
        if (k == 74) {
            actor_requestSpriteAnim(67, (void *)((char *)w + 0x268));
        } else {
            w->charId = 49;
            gfx_initSpriteWorkWithData((void *)((char *)w + 0x9C), s_3636e8, charRes_get(49));
            actor_requestSpriteAnim((k + -58) * 3, (void *)((char *)w + 0x268));
        }
        w->fxScriptPtr = g_35e9e8;
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->flipFlags &= ~2;
        w->flipFlags |= f->flipFlags & 2;
        w->jumpAnimId = 0xFFFF;
        w->releaseFlags = 0;
        w->posX = x0;
        w->posY = y0;
        w->b008 = 10;
        w->drawDepth = gfx_nextObjDepth(w->id, w->b008);
    } else {
        return 0;
    }
    n2 = fx_createEffectTask(t, 0, fx_scriptTask, 0, 0, 0);
    if (n2) {
        w = n2->work;
        if (k == 74) {
            actor_requestSpriteAnim(68, (void *)((char *)w + 0x268));
        } else {
            w->charId = 49;
            gfx_initSpriteWorkWithData((void *)((char *)w + 0x9C), s_3636e8, charRes_get(49));
            actor_requestSpriteAnim((k + -58) * 3 + 1, (void *)((char *)w + 0x268));
        }
        w->fxScriptPtr = g_35e9e8;
        w->id = f->id & 63;
        w->id |= 0x10000;
        w->flipFlags &= ~2;
        w->flipFlags |= f->flipFlags & 2;
        w->jumpAnimId = 0xFFFF;
        w->releaseFlags = 0;
        w->posX = x0;
        w->posY = y0;
        w->b008 = 9;
        w->drawDepth = gfx_nextObjDepth(w->id, w->b008);
        fx_setScreenColor(0);
    } else {
        fx_deleteTask(n1);
        return 0;
    }
    if (!(f->b59c & 4)) {
        FUN_0014e3f0((k - 23) | 256, 0);
    }
    fx_addFollowObject(n1, sx, sy);
    fx_addFollowObject(n2, sx, sy);
    return n1;
}
