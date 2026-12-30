/* Result/demo resource loader (0x176330-0x17B010: result_loadResource, the DEMO_BEHIND_READ / DEMO_BEHIND_VTRANS tasks,
 * result_clearTask). One demo data file is loaded into an arena carved from a heap block; its pack entries (one per resource
 * slot, at most 128) are read, LZ-unpacked and turned into textures in the background, each slot tracked by the per-slot
 * arrays below. Types from how the loader's code uses the memory; sizes from the symbol layout (config/symbol_addrs.txt). */
#ifndef RESULT_H
#define RESULT_H

/* --- loader state (bss 0x9BA378-0x9BB570) --- */
extern void *g_9ba780;          /* 0x9BA780 heap block the arena lives in (heap_allocFirstFit64; freed by heap_freeAndClear /
                                   pool_freeBlockCoalesce) (confirmed) */
extern void *g_9ba7a8;          /* 0x9BA7A8 arena block freed by result_freeHeapPtr before the read tasks start (likely) */
extern unsigned int g_9ba7d8;   /* 0x9BA7D8 per-frame time budget in ticks (time_msToTicks; result_isTimeBudgetSpent) (confirmed) */
extern char g_9babe0[128];      /* 0x9BABE0 per slot: textures released (set by FUN_001770d0) (likely) */
extern unsigned char g_9bac60[128]; /* 0x9BAC60 per slot state bits: 0x01 vtrans pending, 0x02 shared data, 0x04 script flag,
                                       0x08 release armed, 0x10 unpacking, 0x20 vtrans done, 0x40 unpacked, 0x80 released (likely) */
extern char g_9bacf0[128];      /* 0x9BACF0 per slot: unpack running (likely) */
extern int g_9bad78;            /* 0x9BAD78 arena id (heap_arena* functions' first argument, set by FUN_001a5130) (confirmed) */
extern char g_9bad80[128];      /* 0x9BAD80 per slot: unpack started (FUN_001775a0 skips such slots) (guess) */

/* --- data --- */
extern char g_3dd830[16];       /* 0x3DD830 per result id (g_9bad70): has a pack directory (file name in g_3637a0) (likely) */

#endif
