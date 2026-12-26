/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_9baf68 g_9baf68_shared_h
#define result_hasClearResGroup result_hasClearResGroup_shared_h
#define result_getClearResGroupId result_getClearResGroupId_shared_h
#define file_loadResGroupStub file_loadResGroupStub_shared_h
#include "symbols.h"
#include "settings.h"
#undef g_9baf68
#undef result_hasClearResGroup
#undef result_getClearResGroupId
#undef file_loadResGroupStub

/* the result screen object, as far as this function reads it */
typedef struct {
    char pad0[0xBC];
    unsigned char kind;         /* 0xBC */
    unsigned char variant;      /* 0xBD */
} Res176db0;

extern void *g_9baf68;
extern void *g_9ba780;
extern void *g_9ba7a8;
extern int g_9bad78[12];
extern void *heap_arenaAlloc(void *pool, unsigned int size);
extern void FUN_001a5130(void *pool, void *mem, int size);
extern int file_loadDataFile(char *name, void *buf, int size);
extern int FUN_001284a8(char *fmt, ...);
extern char result_hasClearResGroup(unsigned char kind);
extern char *result_getClearResGroupId(char kind, char no);
extern void file_loadResGroupStub(char *a, char *name, int b);

/* FUN_00176db0 0x176DB0, 784 bytes */
/* desc: Loads the result screen's data file for the object's kind (and variant): finds its name in g_loadTbl (kind 11 by the
 * g_settings.b07 choice), frees the cached character data, allocates and fills the pool, loads the resource group, and keeps the
 * pack's first entry in g_9baf68. */
void FUN_00176db0(char *arg)
{
    Res176db0 *o = (Res176db0 *)arg;
    unsigned int i;
    int kind = o->kind;
    int no = -1;
    char *name = 0;
    void *buf;
    char *x;
    int size;
    int n;

    if ((g_9cb285 == 1) && (g_gameMode != 10)) {
        switch (kind) {
        case 3:
        case 4:
        case 5:
        case 6:
            return;
        }
    }
    if (result_hasClearVariant(kind)) {
        result_selectClearVariant((unsigned char *)o);
        no = o->variant;
        for (i = 0; i < 107; i++) {
            if ((g_loadTbl[i].id == kind) && (g_loadTbl[i].var == no)) {
                name = (char *)g_loadTbl[i].val;
                break;
            }
        }
    } else {
        for (i = 0; i < 107; i++) {
            if (g_loadTbl[i].id == kind) {
                if (g_loadTbl[i].id == 11) {
                    switch (g_settings.b07) {
                    case 0:
                        name = (char *)g_loadTbl[i].val;
                        break;
                    default:
                        name = (char *)g_loadTbl[i + 1].val;
                    }
                } else {
                    name = (char *)g_loadTbl[i].val;
                }
                break;
            }
        }
    }
    if (!name) {
        g_9baf68 = 0;
        g_9ba7a8 = 0;
        return;
    }
    scene_GalleryUnlockClearEntry(kind, no);
    file_freeAllCachedCharaData();
    FUN_001284a8(g_3de670);
    size = (g_sizeTbl[kind] + 31) & (~31);
    g_9ba780 = (void *)heap_allocFirstFit64(size);
    if (!g_9ba780) {
        return;
    }
    FUN_001a5130(g_9bad78, g_9ba780, size);
    if (result_hasClearResGroup(kind)) {
        x = result_getClearResGroupId(kind, no);
        file_resetLoadStatus();
        file_loadResGroupStub(g_3dd858, x, 3);
    }
    buf = heap_arenaAlloc(g_9bad78, size);
    if (g_flagTbl[kind]) {
        n = file_loadDataFile(name, buf, size);
    } else {
        n = file_loadDataSync(name, (int)buf);
    }
    heap_arenaResize(g_9bad78, (unsigned int)buf, n);
    heap_arenaSplitPack(g_9bad78, (unsigned int *)buf);
    file_setPackSlot(0, (int)buf);
    g_9baf68 = (void *)file_getPackEntry(0, 0);
}
