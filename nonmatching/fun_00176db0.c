/* NON-MATCHING best attempt: best 95.3%: parked tier 2026-11-26, 6 checks: opt_dead_code off pragma (the optsweep hint) is worse, 85.6% (loops lose strength reduction, the dead copies are still dropped); separate size local, separate locals for the result_getClearResGroupId/heap_arenaAlloc results: unchanged 95.3%; early returns (inverted first condition becomes a sltiu range check, 89.8%); loops as static inline helpers with return inside the loop and *out param: 95.0%, dead copies still dropped. LEAD: saved regs go in reverse declaration order (locals in order size,h,var,s2,id gave id=s0,s2=s1,var=s2,p=s3, 93.9%), so keep id,s2,var order and add a local copy of p declared LAST (char *q = p; use q for p[0xbc]/p[0xbd]/result_selectClearVariant and the size) to get target q/size=s0, var=s1; dead delay-slot copies (0x176F2C, 0x176F5C, 0x177048) and nops (0x176EEC, 0x176F3C) still unexplained. Code below is the 95.3% version. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define result_hasClearVariant FUN_001769f0_shared_h
#define result_hasClearResGroup FUN_00176a20_shared_h
#define result_getClearResGroupId FUN_00178470_shared_h
#define result_selectClearVariant FUN_0017a530_shared_h
#define file_loadResGroupStub FUN_0018d6f0_shared_h
#define heap_arenaResize FUN_001a54f0_shared_h
#define heap_arenaSplitPack FUN_001a5710_shared_h
#define file_freeAllCachedCharaData FUN_0032d220_shared_h
#define scene_GalleryUnlockClearEntry FUN_00342800_shared_h
#include "symbols.h"
#undef result_hasClearVariant
#undef result_hasClearResGroup
#undef result_getClearResGroupId
#undef result_selectClearVariant
#undef file_loadResGroupStub
#undef heap_arenaResize
#undef heap_arenaSplitPack
#undef file_freeAllCachedCharaData
#undef scene_GalleryUnlockClearEntry
extern void FUN_001284a8(char *, ...);
extern char g_9bad78[];
extern int g_9ba780, g_9ba7a8;
extern unsigned char g_loadTbl4[];
extern int g_loadTbl8[];
extern int FUN_001a5130(char *, int, int);
extern int heap_arenaAlloc(char *, int);
extern int file_loadDataFile(int, int, int);
extern int heap_arenaResize(char *, int, int);
extern int heap_arenaSplitPack(char *, int);
extern void scene_GalleryUnlockClearEntry(int, int);
extern void file_freeAllCachedCharaData(void);
extern int result_getClearResGroupId(signed char, signed char);
extern void result_selectClearVariant(void *);
extern int result_hasClearVariant(unsigned char);
extern int result_hasClearResGroup(unsigned char);
extern int file_loadResGroupStub(char *, int, int);

/* FUN_00176db0 0x176DB0, 784 bytes */
void FUN_00176db0(char *p)
{
    int id;
    int s2;
    int var;
    unsigned i;

    s2 = 0;
    id = (unsigned char)p[0xbc];
    var = -1;

    if (g_9cb285 != 1 || g_gameMode == 10 || (id != 6 && id != 5 && id != 4 && id != 3)) {
        if (result_hasClearVariant(id)) {
            result_selectClearVariant(p);
            var = (unsigned char)p[0xbd];
            for (i = 0; i < 107; i++) {
                if (id == g_loadTbl[i].id && var == g_loadTbl[i].var) {
                    s2 = g_loadTbl[i].val;
                    goto found;
                }
            }
        } else {
            for (i = 0; i < 107; i++) {
                if (id == g_loadTbl[i].id) {
                    if (g_loadTbl4[i * 8] == 11) {
                        switch (g_settings.b07) {
                        case 0: s2 = g_loadTbl[i].val; goto found;
                        default: s2 = g_loadTbl8[i * 2]; goto found;
                        }
                    } else {
                        s2 = g_loadTbl[i].val;
                        goto found;
                    }
                }
            }
        }
    found:
        if (s2 == 0) {
            g_9baf68 = 0;
            g_9ba7a8 = 0;
            return;
        }
        scene_GalleryUnlockClearEntry(id, var);
        file_freeAllCachedCharaData();
        FUN_001284a8(g_3de670);
        p = (char *)((g_sizeTbl[id] + 31) & ~31);
        g_9ba780 = heap_allocFirstFit64((int)p);
        if (g_9ba780 != 0) {
            FUN_001a5130(g_9bad78, g_9ba780, (int)p);
            if (result_hasClearResGroup(id)) {
                var = result_getClearResGroupId(id, var);
                file_resetLoadStatus();
                file_loadResGroupStub(g_3dd858, var, 3);
            }
            var = heap_arenaAlloc(g_9bad78, (int)p);
            heap_arenaResize(g_9bad78, var, g_flagTbl[id] ? file_loadDataFile(s2, var, (int)p) : (int)file_loadDataSync((void *)s2, var));
            heap_arenaSplitPack(g_9bad78, var);
            file_setPackSlot(0, var);
            g_9baf68 = (char *)file_getPackEntry(0, 0);
        }
    }
}
