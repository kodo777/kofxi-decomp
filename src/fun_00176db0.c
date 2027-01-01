#include "symbols.h"
#include "settings.h"
/* the result screen object, as far as this function reads it */
typedef struct {
    char pad0[0xBC];
    unsigned char kind;         /* 0xBC */
    unsigned char variant;      /* 0xBD */
} Res176db0;
extern unsigned short g_9ba7c0;
extern unsigned short g_9ba7c8;
extern unsigned short g_9ba7b8;
extern unsigned short g_363800;
extern short g_3637f0;
extern short g_9ba7d0;
extern short g_3637d8;
extern int g_9ba7e0[];
extern short g_3637e0;
extern int g_9bace0;
extern Task *g_9ba378;
extern Task *g_9ba37c;
extern int  g_9ba790;
extern char *g_3637a0[14];
extern short g_9bad70;
extern char g_9ba788;
extern short g_3637e8;
extern int file_loadDataFile(char *path, int base, int off);
extern void gfx_bindTextureStub(NjTexList *list);
extern int file_openPackHandle(int name);
extern int file_bytesToSectorsStub(int);
extern void file_readSectorsStub(int, int, void *);
extern void file_seekStub(int, int, int);
extern void gfx_setTextureInfoStub(void *dst, void *src, int a, int w, int h);
extern void gfx_loadTextureStub(void *a, void *b, int c, int d);
extern void file_setLoadHeap(int arena);
extern void debug_nameStub(void *p);
extern void gfx_stopTextureLoadStub(void);
extern void pool_freeBlockCoalesce(int key);
void result_loadDemoFile(char *arg);
int result_isDataLoaded(void);
void FUN_001770d0(void);
long result_getNextReadIndex(int count);
void result_behindReadTask(void);
void result_onUnpackDone(void);
void FUN_001775a0(short i);
int result_loadPackDirectory(char *name, int id);
void result_behindVtransTask(void);
long result_getNextVtransIndex(void);
void result_loadVtransTexture(ResSlot *s);
void FUN_00177cf0(ResTexHdr *h, NjTexName *out);
void result_createClearTask(void);
char result_allocVtransBuffer(unsigned short idx);
ResTexHdr *result_getResData(unsigned short idx);
void result_resetLoadState(void);
void result_createReadTasks(void);
int result_isTimeBudgetSpent(unsigned int a);
void result_freeResEntry(unsigned short id);
void result_clearTask(int *arg);
void result_clearFlag(void);
signed char result_getClearState(void);
char *result_getClearResGroupId(int a, int b);

/* result_loadDemoFile 0x176DB0, 784 bytes */
/* desc: Loads the demo or clear-demo file for the given kind (DEMO\OPENING.GRC) into a new arena and sets the data pointer; the
 * DMO_CLEAR_TASK (0x177DE0) tears it down. */
void result_loadDemoFile(char *arg)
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
    debug_printf(g_3de670);
    size = (g_sizeTbl[kind] + 31) & (~31);
    g_9ba780 = (void *)heap_allocFirstFit64(size);
    if (!g_9ba780) {
        return;
    }
    FUN_001a5130(&g_9bad78, (int)g_9ba780, size);
    if (result_hasClearResGroup(kind)) {
        x = result_getClearResGroupId((char)kind, (char)no);
        file_resetLoadStatus();
        file_loadResGroupStub(g_3dd858, x, 3);
    }
    buf = (void *)heap_arenaAlloc(&g_9bad78, size);
    if (g_flagTbl[kind]) {
        n = file_loadDataFile(name, (int)buf, size);
    } else {
        n = file_loadDataSync(name, (int)buf);
    }
    heap_arenaResize(&g_9bad78, (unsigned int)buf, n);
    heap_arenaSplitPack(&g_9bad78, (unsigned int *)buf);
    file_setPackSlot(0, (int)buf);
    g_9baf68 = (ResData *)file_getPackEntry(0, 0);
}
/* result_isDataLoaded 0x1770C0, 16 bytes */
/* desc: Returns whether the result/demo data pointer is set. */
int result_isDataLoaded(void)
{
    return g_9baf68 != 0;
}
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
    ResSlot *slot;
    NjTexList *list;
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
            max = list->nbTexture;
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
        list->nbTexture = 0;
        slot->info = 0;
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
/* result_getNextReadIndex 0x177350, 208 bytes */
/* desc: Returns the next resource index waiting to be read, or -1. */
long result_getNextReadIndex(int count)
{
    short cur = g_3637f0;
    int idx;

    if (g_9ba7d0 < cur) {
        return -1;
    }
    idx = g_9ba7b0[cur * 2];
    if (idx == -1) {
        return -1;
    }
    if (g_9bac60[idx] & 0x40) {
        g_3637f0 = cur + 1;
        return -1;
    }
    if (g_9ba380[idx] != 0 || g_9ba580[idx] != 0) {
        return -1;
    }
    return (short)idx;
}
/* result_behindReadTask 0x177420, 192 bytes */
/* desc: DEMO_BEHIND_READ task that fetches pack entries in the background while the arena has room. */
void result_behindReadTask(void)
{
    unsigned a;
    unsigned b;
    short idx;
    int s0;

    if (g_9baf68 == 0) return;
    s0 = (short)g_9baf68->count;
    while (1) {
        idx = result_getNextReadIndex(s0);
        if (idx < 0) break;
        g_9ba380[idx] = (LzPacked *)file_getPackEntry(0, idx + 1);
        heap_getArenaFreeStats(&g_9bad78, &a, &b);
        if (g_9ba380[idx]->size > b) {
            g_9ba380[idx] = 0;
            break;
        }
        FUN_001775a0(idx);
    }
}
/* result_onUnpackDone 0x1774e0, 192 bytes */
/* desc: Unpack completion callback that frees the packed data, updates the entry flags and advances the read cursor. */
void result_onUnpackDone(void)
{
    short idx = g_3637d8;
    char *p = g_9bacf0 + idx;

    if (*p != 0) {
        LzPacked **q = g_9ba380 + idx;
        if (*q != 0) {
            heap_arenaFree(&g_9bad78, (unsigned)*q);
            *q = 0;
        }
        {
            unsigned char *r;
            *p = 0;
            r = g_9bac60 + idx;
            *r |= 0x40;
            g_3637d8 = -1;
            *r &= 0xef;
        }
    }
    g_3637f0 = g_3637f0 + 1;
}
/* FUN_001775a0 0x1775A0, 432 bytes */
/* desc: Starts unpacking result slot i (or, for -1, the first loaded slot not yet unpacked) when the unpacker is idle; marks the slot
 * (bit 4) and remembers it in g_3637d8, or clears both when the unpacker cannot start. */
void FUN_001775a0(short i)
{
    int j;
    int n;

    n = g_9baf68->count;
    if (i < -1 || i >= n) {
        return;
    }
    if (file_isUnpackDone()) {
        if (g_3637d8 >= 0) {
            return;
        }
        if (i < 0) {
            for (j = 0; j < n; j++) {
                if (!g_9ba380[j]) {
                    continue;
                }
                if (!g_9bad80[j]) {
                    i = j;
                    break;
                }
            }
            if (i < 0) {
                return;
            }
        }
        if (!g_9ba580[i]) {
            g_9ba580[i] = file_createUnpackLzTask(g_9ba380[i], g_9ba7d8, &g_9bad78, result_onUnpackDone);
            if (g_9ba580[i]) {
                g_9bacf0[i] = 1;
                g_9bac60[i] |= 0x10;
                g_3637d8 = i;
            } else {
                g_9bacf0[i] = 0;
                g_9bac60[i] &= 0xEF;
                g_3637d8 = -1;
            }
        }
    }
}
/* result_loadPackDirectory 0x177750, 624 bytes */
static inline int FUN_00177750_inline(char *name)
{
  return file_openPackHandle((int)name);
}

/* desc: Reads a file's entry count and 12-byte records from disc and copies two words per entry into a table. */
int result_loadPackDirectory(char *name, int id)
{
  int n;
  int cnt;
  int i;
  int n2;
  int sz1;
  int sz2;
  register int h;
  unsigned short *p;
  int *q;
  int *a;
  int *b;
  h = FUN_00177750_inline(name);
  n = file_bytesToSectorsStub(2);
  sz1 = n << 11;
  p = (unsigned short *) heap_arenaAlloc(&g_9bad78, sz1);
  if (p != 0)
  {
    cnt = 0;
    mem_setBlocks32(p, cnt, sz1 >> 5);
    file_readSectorsStub(h, n, p);
    cnt = *p;
    heap_arenaFree(&g_9bad78, (unsigned)p);
    n2 = file_bytesToSectorsStub((cnt * 12) + 4);
    sz2 = n2 << 11;
    q = (int *) heap_arenaAlloc(&g_9bad78, sz2);
    if (q != 0)
    {
      mem_setBlocks32(q, 0, sz2 >> 5);
      file_seekStub(h, 0, 1);
      file_readSectorsStub(h, n2, q);
      a = q + 2;
      b = q + 3;
      for (i = n2 * 0; i < cnt; i++)
      {
        g_9ba7e0[(i * 2) + 1] = a[i * 3];
        g_9ba7e0[i * 2] = b[i * 3];
      }

      heap_arenaFree(&g_9bad78, (unsigned)q);
      return h;
    }
    return 0;
  }
  return 0;
}
/* result_behindVtransTask 0x1779C0, 480 bytes */
/* desc: DEMO_BEHIND_VTRANS task that processes unpacked resources within a per-frame time budget. */
void result_behindVtransTask(void)
{
    unsigned lim = g_9ba7d8;
    int cur;
    short n;
    int cnt;
    int link;
    unsigned char *p;

    for (cur = g_3637e0;; cur = g_3637e0) {
        if (cur >= 0) {
            cnt = g_9baf70[cur].list.nbTexture;
            do {
                if (!(!result_isTimeBudgetSpent(lim))) goto out;
                g_9ba7c8++;
            } while (g_9ba7c8 < cnt);
            p = g_9bac60 + cur;
            g_3637e0 = -1;
            *p &= 0xFE;
            g_3637f8++;
            *p |= 0x20;
        }
        g_9ba7c8 = 0;
        n = result_getNextVtransIndex();
        g_3637e0 = n;
        if (n < 0) goto out;
        if (result_allocVtransBuffer(n) == 0) goto out;
        link = (g_9baf70[n].info >> 12) - 1;
        if (link == n) {
            result_loadVtransTexture(&g_9baf70[n]);
        } else {
            g_3637e0 = -1;
            g_9bac60[n] |= 0x80;
            result_freeHeapPtr(&g_9ba580[n]);
            result_freeHeapPtr(&g_9baf70[n].list.textures);
            g_3637f8++;
        }
        if (result_isTimeBudgetSpent(lim)) goto out;
    }
out:
    return;
}
/* result_getNextVtransIndex 0x177BA0, 288 bytes */
/* desc: Returns the next resource index ready for transfer, or -1. */
long result_getNextVtransIndex(void)
{
    int cur = g_3637f8;
    int idx;

    if (g_9ba7d0 < cur) {
        return -1;
    }
    idx = g_9ba7b0[cur * 2 + 1];
    if (idx == -1) {
        return -1;
    }
    if (g_9bac60[idx] & 0x20) {
        g_3637f8 = cur + 1;
        return -1;
    }
    if (g_9ba580[idx] == 0) {
        if (g_9babe0[idx] != 0) {
            g_3637f8 = cur + 1;
        }
        return -1;
    }
    if (g_9bacf0[idx] != 0) {
        return -1;
    }
    if (g_9baf70[idx].list.textures != 0) {
        g_3637f8 = cur + 1;
        return -1;
    }
    return (short)idx;
}
/* result_loadVtransTexture 0x177CC0 */
/* desc: Loads a texture for an entry from the data of the resource its flags link to. */
void result_loadVtransTexture(ResSlot *s)
{
    int idx = (s->info >> 12) - 1;
    ResTexHdr *t = *(ResTexHdr **)((char *)g_9ba580 + idx * 4);
    FUN_00177cf0(t, s->list.textures);
}

/* FUN_00177cf0 0x177CF0 */
void FUN_00177cf0(ResTexHdr *h, NjTexName *out)
{
    char buf[9216];
    int i;
    int n = h->cols * h->rows;
    int w = h->w;
    int hh = h->h;
    int stride = w * hh * 2;
    int base = h->texBase;
    int fl = h->kind | 0x100;
    char *src = (char *)h + h->dataOff;
    char *p;
    NjTexName *o;
    i = 0;
    if (i < n) {
        o = out;
        p = buf;
        do {
            gfx_setTextureInfoStub(p, src, fl, w, hh);
            gfx_loadTextureStub(o, p, base + i, 0x40800000);
            i++;
            src += stride;
            p += 36;
            o++;
        } while (i < n);
    }
}
/* result_createClearTask 0x177DE0, 80 bytes */
/* desc: Creates the DMO_CLEAR_TASK that tears down the demo data and marks the clear state as started. */
void result_createClearTask(void)
{
    ResClearWork *d = task_create(result_clearTask, "DMO_CLEAR_TASK", 250, 6, 0)->work;
    d->next = 0;
    d->state = 1;
    d->count = 0;
    g_9bace8 = 1;
}
#pragma push
#pragma opt_propagation off
/* desc: Allocates an entry's transfer buffer from its unpacked header if it does not have one. */
char result_allocVtransBuffer(unsigned short idx) {
    ResTexHdr *s;
    ResSlot *e;
    int n;
    int p;
    int sz = 12;

    if (g_9bacf0[idx] != 0) {
        return 0;
    }
    e = &g_9baf70[idx];
    if (e->list.textures == 0) {
        s = g_9ba580[idx];
        n = s->cols * s->rows;
        p = heap_arenaAlloc(&g_9bad78, (sz * n + 31) & ~31);
        if (p != 0) {
            e->list.textures = (NjTexName *)p;
            e->list.nbTexture = n;
            e->info = s->texBase;
            return 1;
        }
        return 0;
    }
    return e->info != 0;
}
#pragma pop
/* result_getResData 0x177F10, 32 bytes */
/* desc: Returns the unpacked data pointer of a resource index. */
ResTexHdr *result_getResData(unsigned short idx)
{
    return g_9ba580[idx];
}
/* result_resetLoadState 0x177F30, 64 bytes */
/* desc: Frees the previous buffer and resets the demo load globals and object tables before the data is checked. */
void result_resetLoadState(void)
{
    heap_freeAndClear((int *)&g_9ba780);
    file_setUnpackDone();
    result_initLoadTables();
    g_9bace0 = 0;
    result_resetObjTables();
}
/* result_createReadTasks 0x177F70, 208 bytes */
/* desc: Sets the load heap and creates the DEMO_BEHIND_READ and DEMO_BEHIND_VTRANS tasks. */
void result_createReadTasks(void)
{
    result_freeHeapPtr(&g_9ba7a8);
    file_setUnpackDone();
    result_buildResIndexTable((char *)g_9baf68);
    file_setLoadHeap((int)&g_9bad78);
    g_9ba378 = task_create(result_behindReadTask, "DEMO_BEHIND_READ", 0xFE, 0, 0);
    g_9ba37c = task_create(result_behindVtransTask, "DEMO_BEHIND_VTRANS", 0xFD, 0, 0);
    if (g_3dd830[g_9bad70] != 0) {
        g_9ba790 = result_loadPackDirectory(g_3637a0[g_9bad70], g_9bad70);
    }
}
/* result_isTimeBudgetSpent 0x178040, 80 bytes */
/* desc: Returns nonzero once the time elapsed since the stored timestamp reaches the given budget. */
int result_isTimeBudgetSpent(unsigned int a)
{
    int g = g_9bda28;
    int r = sys_getTimeMicros();
    return -((unsigned int)sys_getTimeDiff(g, r) >= a);
}
/* result_freeResEntry 0x178090, 224 bytes */
/* desc: Frees all buffers of one resource index and clears its state flags. */
void result_freeResEntry(unsigned short id)
{
    int idx = id;
    ResSlot *p;
    unsigned char *f;

    if (idx < 128) {
        p = &g_9baf70[idx];
        if (p->list.textures != 0) {
            debug_nameStub(p);
            result_freeHeapPtr(&p->list.textures);
        }
        f = &g_9bac60[idx];
        *f &= 0xdf;
        if (p != 0) {
            p->info = 0;
        }
        result_freeHeapPtr(&g_9ba580[idx]);
        result_freeHeapPtr(&g_9ba380[idx]);
        *f = 0;
        g_9bad80[idx] = 0;
        g_9bacf0[idx] = 0;
    }
}
/* result_clearTask 0x178170, 736 bytes */
/* desc: Task created as the demo clear task, which unloads the demo data over several frames and then destroys itself. */
void result_clearTask(int *arg)
{
    int a, b;
    unsigned lim;
    ResClearWork *st;

    st = (ResClearWork *) arg[4];
    lim = g_9ba7d8;

    switch (st->state) {
    case 1:
        file_cancelUnpack();
        gfx_stopTextureLoadStub();
        if (g_9ba788) file_cancelAsyncLoad(&g_9bace0);
        if (g_3dd830[g_9bad70]) file_cancelAsyncLoad(&g_9ba790);
        st->state = 2;
        g_9bace8 = 2;
        if (result_isTimeBudgetSpent(lim)) return;
    case 2:
        result_freeHeapPtr(&g_9ba7a8);
        if (g_9baf68) {
            int r = file_getLoadTarget();
            if (r == (int) g_9baf68 && FUN_00163de0() != 1) {
                file_resetAsyncLoad();
                result_freeHeapPtr(&g_9baf68);
                break;
            }
            if (g_9baf68->mesOff) {
                file_releaseMesData();
                g_9bd514 = 0;
            }
            st->count = g_9baf68->count;
            result_freeHeapPtr(&g_9ba7b0);
            result_freeHeapPtr(&g_9baf68);
            st->state = 3;
            g_9bace8 = 3;
            if (result_isTimeBudgetSpent(lim)) return;
    case 3:
            a = st->count;
            for (b = st->next; b < a; b++) {
                result_freeResEntry(b);
                if (result_isTimeBudgetSpent(lim)) {
                    st->next = b + 1;
                    return;
                }
            }
            st->state = 4;
            g_9bace8 = 4;
        }
    }
    if (g_9ba780) {
        heap_arenaClear(&g_9bad78);
        pool_freeBlockCoalesce((int)g_9ba780);
        g_9ba780 = 0;
    }
    if (result_usesClearMesData(*(unsigned char *) &g_9bad70)) {
        g_9bd514 = 0;
        file_releaseMesData();
    }
    if (result_hasClearResGroup(*(unsigned char *) &g_9bad70))file_freeResGroup(3);
    g_3637d8 = -1;
    g_9ba788 = 0;
    g_3637e0 = -1;
    g_9bace0 = 0;
    g_3637e8 = -1;
    st->state = 5;
    g_9bace8 = 5;
    task_destroy(arg);
    file_clearLoadHeap();
}
/* result_clearFlag 0x178450, 16 bytes */
void result_clearFlag(void)
{
    g_9bace8 = 0;
}
/* result_getClearState 0x178460, 16 bytes */
/* desc: Returns the progress state of the demo clear task (0 not started, 5 done). */
signed char result_getClearState(void)
{
    return *(signed char *)&g_9bace8;
}
/* result_getClearResGroupId 0x178470, 240 bytes */
/* desc: Looks up the clear-demo resource id for a character, also matching the variant for characters that have flag bit 2. */
char *result_getClearResGroupId(int a, int b)
{
    unsigned i;    if (result_hasClearResSecondKey(a & 0xff)) {
        for (i = 0; i < 15; i++) {
            if ((signed char)a == g_3dd770[i].k0 && (signed char)b == g_3dd770[i].k1)
                return g_3dd770[i].v;
        }
    } else {
        for (i = 0; i < 15; i++) {
            if ((signed char)a == g_3dd770[i].k0)
                return g_3dd770[i].v;
        }
    }
    return 0;
}
