/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_0019f390 FUN_0019f390_shared_h
#define g_9baf68 g_9baf68_shared_h
#include "symbols.h"
#undef FUN_0019f390
#undef g_9baf68

/* a texture list: its textures and how many */
typedef struct {
    void *textures;
    unsigned int count;
} TexList;

/* one result-screen texture slot (12 bytes) */
typedef struct {
    TexList list;
    unsigned int loaded;
} ResTex;

/* the result data's header: 0x4 the number of slots */
typedef struct {
    unsigned short w0;
    unsigned short w2;
    unsigned short count;
} ResHead;

extern ResHead *g_9baf68;
extern ResTex g_9baf70[];
extern unsigned short g_9ba7c0;
extern unsigned short g_9ba7c8;
extern unsigned short g_9ba7b8;
extern unsigned short g_363800;
extern int g_9ba7d8;
extern unsigned char g_9bac60[];
extern unsigned char g_9babe0[];
extern int g_9ba380[];
extern void gfx_bindTextureStub(TexList *list);
extern void FUN_0019f390(int i);
extern void result_freeHeapPtr(void *p);

/* FUN_001770d0 0x1770D0, 640 bytes: frees the textures of the result slots marked for release, resuming at
 * g_9ba7c0 (slot) and g_9ba7b8 (texture) and stopping when the frame's time budget g_9ba7d8 is spent */
void FUN_001770d0(void)
{
    unsigned char keep;
    unsigned char keepShared;
    unsigned char wanted;
    int i;
    int j;
    int max;
    int n;
    ResTex *slot;
    TexList *list;
    int budget;
    int k;
    unsigned char *flags;
    unsigned short at;

    keep = 0xBC;
    flags = 0;
    wanted = 0x0A;
    slot = 0;
    max = 0;
    k = 0;
    list = 0;
    keepShared = 0xD3;
    n = g_9baf68->count;
    /* g_9ba7c0 read through the address of g_9ba7c8: only so is its address formed first, as in the original */
    at = *(unsigned short *)((unsigned char *)&g_9ba7c8 - 8);
    budget = g_9ba7d8;
    if (at >= n) {
        at = g_9ba7c0 = 0;
    }
    for (i = at; i < n; i++) {
        flags = &g_9bac60[i];
        if (!(*flags & 0x40)) {
            continue;
        }
        if (!(*flags & wanted)) {
            continue;
        }
        if (!(*flags & 0x80)) {
            continue;
        }
        if (!(*flags & 0x08)) {
            if (*flags & 0x02) {
                *flags |= 0x08;
            }
            continue;
        }
        slot = &g_9baf70[i];
        list = &slot->list;
        if (list->textures) {
            gfx_bindTextureStub(list);
            if (i == g_363800) {
                k = g_9ba7b8;
            }
            max = list->count;
            for (j = k; j < max; j++) {
                if (result_isTimeBudgetSpent(budget)) {
                    g_9ba7b8 = j;
                    return;
                }
                FUN_0019f390(j);
            }
        }
        g_363800 = 0xFFFF;
        g_9ba7b8 = 0;
        result_freeHeapPtr(&list->textures);
        list->count = 0;
        slot->loaded = 0;
        g_9babe0[i] = 1;
        if (*flags & 0x02) {
            result_freeHeapPtr(&g_9ba580[i]);
            result_freeHeapPtr(&g_9ba380[i]);
            *flags &= keepShared;
        }
        *flags &= keep;
        *flags &= 0x7F;
        if (result_isTimeBudgetSpent(budget)) {
            return;
        }
    }
    g_9ba7c0 = 0;
}
