#include "symbols.h"
typedef struct N { int pad0; struct N *next; int *val; } N;
typedef struct TNode {
    int unk0;
    struct TNode *next;
    struct TNode *child;
    int unkC;
    struct TInfo *info;
} TNode;
struct TInfo {
    char pad[0x24];
    unsigned int flags;
};
typedef struct N30D380 {
    int pad0;
    int pad4;
    void *next;
    int padC;
    int *sub;
} N30D380;
typedef struct Inner {
    char pad0[0x20];
    void *unk20;
    unsigned int unk24;
    int unk28;
} Inner;
typedef struct Node {
    char pad0[4];
    struct Node *next;
    Inner *inner;
    unsigned int cnt;
} Node;
typedef struct Owner {
    char pad0[0x1c];
    Node *head;
} Owner;
extern unsigned short g_1d21e40;
extern unsigned char g_1d21e38;
extern int g_1d21e08;
extern int g_1d21e28;
extern int g_1d31e60;
extern int g_1d31e68;
extern char g_1d347a0[];
#define g_9bd9c0_f (*(float *)&g_9bd9c0)
void FUN_0030c060(void *a);
void FUN_0030c2a0(void *a);
void FUN_0030c700(void *a);
void stage_updateColorAnims(void *a);
void FUN_0030bf00(void *a);
void stage_updateTreeTransforms(void *a);
void stage_drawLayers(void *a);
void gfx_drawBlackOverlay(float f);
void stage_applyAlphaAnim(int *a);
void stage_applyAlphaAnims(int *a);
void stage_stopAnimTree(int a, TNode *n, int c);
void stage_stopAnimNode(void *a, N30D380 *n, int kind, int c);
void stage_stopAnimEntry(void *a0, int *p, int a2, int a3);
void stage_updateAnimStopTimers(Owner *o);
void stage_updateAnims(void *a);
void stage_requestDraw(void);
void stage_drawFrame(void);
void stage_playCameraAnimOnce(void);
void stage_stopCameraAnim(void);

/* stage_applyAlphaAnim 0x30C780, 2864 bytes */
/* desc: Scales three per-triangle vertex words (apparently alpha) in a stage model's packet by the current frame's float factor. */
void stage_applyAlphaAnim(int *a)
{
    int *obj = (int *)a[8];
    if (((int *)obj[4])[0x158 / 4] != 0) {
        unsigned int i;
        unsigned int n;
        unsigned int *src;
        unsigned int *dst;
        float scale;
        scale = ((float *)a[12])[obj[44]];
        dst = (unsigned int *)(obj[46] + 16);
        src = (unsigned int *)a[11];
        n = a[9];
        for (i = 0; i < n; i++) {
            dst[3] = (unsigned int)(scale * src[0]);
            dst[15] = (unsigned int)(scale * src[1]);
            dst[27] = (unsigned int)(scale * src[2]);
            src += 3;
            dst += 36;
        }
    }
}
/* stage_applyAlphaAnims 0x30D2B0, 80 bytes */
/* desc: Applies the alpha animation to every entry in the model's list. */
void stage_applyAlphaAnims(int *a)
{
    N *n = *(N **)((char *)a + 24);
    while (n) {
        stage_applyAlphaAnim(n->val);
        n = n->next;
    }
}
/* stage_stopAnimTree 0x30D300, 128 bytes */
/* desc: Sets the animation-stopped flag on a node, its children and its siblings, recursively. */
void stage_stopAnimTree(int a, TNode *n, int c)
{
    n->info->flags |= 0x10000000;
    if (n->child != 0) {
        stage_stopAnimTree(a, n->child, c);
    }
    if (n->next != 0) {
        stage_stopAnimTree(a, n->next, c);
    }
}
/* stage_stopAnimNode 0x30D380, 80 bytes */
/* desc: Sets the animation-stopped flag on one node and, for kind 2, on the tree linked from it. */
void stage_stopAnimNode(void *a, N30D380 *n, int kind, int c)
{
    n->sub[9] |= 0x10000000;
    if (kind == 2) {
        if (n->next != 0) {
            stage_stopAnimTree((int)a, n->next, c);
        }
    }
}
/* stage_stopAnimEntry 0x30D3D0, 32 bytes */
/* desc: Sets the animation-stopped flag on a single entry of the kind-3 target type. */
void stage_stopAnimEntry(void *a0, int *p, int a2, int a3)
{
    p[3] |= 0x10000000;
}
/* desc: Counts up each pending stop timer and stops the target's animation once its delay is reached. */
void stage_updateAnimStopTimers(Owner *o) {
    Node *n = o->head;
    if (n != 0) {
        do {
            if (n->cnt != -1) {
                unsigned int c = n->cnt + 1;
                Inner *i = n->inner;
                unsigned int a3;
                int a2;
                n->cnt = c;
                a3 = i->unk24;
                if (c >= a3) {
                    a2 = i->unk28;
                    if (a2 == 3) {
                        stage_stopAnimEntry(o, i->unk20, a2, a3);
                    } else {
                        stage_stopAnimNode(o, i->unk20, a2, a3);
                    }
                    n->cnt = -1;
                }
            }
            n = n->next;
        } while (n != 0);
    }
}
/* stage_updateAnims 0x30D4A0, 80 bytes */
/* desc: Runs the stop timers and all the stage animation updaters for one frame. */
void stage_updateAnims(void *a)
{
    stage_updateAnimStopTimers(a);
    stage_updateColorAnims(a);
    FUN_0030c060(a);
    FUN_0030c2a0(a);
    FUN_0030c700(a);
    stage_applyAlphaAnims(a);
}
/* stage_requestDraw 0x30D4F0, 16 bytes */
/* desc: Sets the flag that makes the main loop's stage routine update and draw the stage this frame. */
void stage_requestDraw(void)
{
    g_1d11df0 = 1;
}
/* stage_drawFrame 0x30D500, 304 bytes */
/* desc: Per-frame stage render entry called from sys_main: resets counters, updates anims, builds camera and draws all nodes. */
void stage_drawFrame(void)
{
    if (g_1d21e40 == 0) {
        if (g_9e9738 != 0) {
            if (g_1d21e38 == 0) {
                return;
            }
        } else {
            if (g_1d11df0 == 0) {
                g_1d21e38 = 0;
                return;
            }
        }
        g_1d21e30 = 0;
        g_1d21e18 = 0;
        g_1d21e10 = 0;
        g_1d21e08 = 0;
        g_1d31e60 = 0;
        g_1d21e28 = 0;
        g_1d31e68 = -1;
        if (g_9e9738 == 0) {
            stage_updateAnims(g_1d347a0);
        }
        stage_updateTreeTransforms(g_1d347a0);
        FUN_0030bf00(g_1d347a0);
        stage_buildViewMatrices();
        stage_uploadAnimTextures();
        stage_drawLayers(g_1d347a0);
        if (g_9bd9c8 & 2) {
            gfx_drawBlackOverlay(g_9bd9c0_f);
        }
        g_1d21e38 |= 0xF0;
        g_1d11df0 = 0;
    }
}
/* stage_playCameraAnimOnce 0x30D630, 80 bytes */
/* desc: Clears the stopped flag and sets the one-shot flag on the animation of each node in the stage camera list. */
void stage_playCameraAnimOnce(void)
{
    L30d680 *p;
    for (p = g_1d34778; p != 0; p = p->next) {
        p->node->flags &= 0xEFFFFFFF;
        p->node->flags |= 0x20000000;
    }
}
/* stage_stopCameraAnim 0x30D680, 64 bytes */
/* desc: Sets the animation-stopped flag on each node in the stage camera list. */
void stage_stopCameraAnim(void)
{
    L30d680 *p;
    for (p = g_1d34778; p != 0; p = p->next) {
        p->node->flags |= 0x10000000;
    }
}
