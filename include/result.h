/* Result/demo resource loader (0x176330-0x17B010: result_loadResource, the DEMO_BEHIND_READ / DEMO_BEHIND_VTRANS tasks,
 * result_clearTask). One demo data file is loaded into an arena carved from a heap block; its pack entries (one per resource
 * slot, at most 128) are read, LZ-unpacked and turned into textures in the background, each slot tracked by the per-slot
 * arrays below. Types from how the loader's code uses the memory; sizes from the symbol layout (config/symbol_addrs.txt). */
#ifndef RESULT_H
#define RESULT_H

/* Demo data header (pack entry 0 of the loaded file, g_9baf68). */
typedef struct ResData {
    int u00;                    /* 0x00 never read by the loader */
    unsigned short count;       /* 0x04 number of resource slots (pack entries 1..count) (confirmed) */
    unsigned short u06;         /* 0x06 */
    int u08;                    /* 0x08 */
    int off0c;                  /* 0x0C offset from the header: work words 1 and 3 of result_setDataPointers (likely: script) */
    int off10;                  /* 0x10 offset from the header: work word 4 of result_setDataPointers */
    int mesOff;                 /* 0x14 offset of the message text, 0 = none (result_createMessTask, result_clearTask) (confirmed) */
} ResData;

/* Packed (LZ) resource as read from the pack (g_9ba380[i], file_createUnpackLzTask's input). */
typedef struct LzPacked {
    int size;                   /* 0x0 unpacked size (compared with the arena's largest free block before unpacking) (confirmed) */
    char data[1];               /* 0x4 LZ stream */
} LzPacked;

/* Unpacked resource (g_9ba580[i]): a texture sheet, as far as the loader reads its header. */
typedef struct ResTexHdr {
    int u00;                    /* 0x00 */
    unsigned int texBase;       /* 0x04 first texture id (FUN_00177cf0 loads base + cell); bits 12..: 1 + slot whose resource
                                   holds the pixel data (copied into ResSlot.info) (likely) */
    unsigned int u08;           /* 0x08 */
    int dataOff;                /* 0x0C offset of the pixel data from the header (confirmed) */
    short w;                    /* 0x10 cell width (confirmed) */
    short h;                    /* 0x12 cell height (confirmed) */
    unsigned char cols;         /* 0x14 cells across (confirmed: cols * rows textures) */
    unsigned char rows;         /* 0x15 */
    unsigned char u16[2];       /* 0x16 */
    unsigned char kind;         /* 0x18 texture format (ORed with 0x100 for gfx_setTextureInfoStub) (likely) */
} ResTexHdr;

/* One resource slot's texture state (g_9baf70[i], 12 bytes). */
typedef struct ResSlot {
    NjTexList list;             /* 0x0 textures allocated by result_allocVtransBuffer (cols * rows entries) (confirmed) */
    unsigned int info;          /* 0x8 ResTexHdr.texBase of the slot's resource; 0 = not set up (confirmed) */
} ResSlot;

/* DMO_CLEAR_TASK work area (result_createClearTask, result_clearTask). */
typedef struct ResClearWork {
    unsigned short count;       /* 0x0 slots to free (ResData.count, saved before the data is freed) (confirmed) */
    unsigned short next;        /* 0x2 next slot to free, kept across frames (confirmed) */
    unsigned char state;        /* 0x4 1..5, mirrored in g_9bace8 (result_getClearState) (confirmed) */
} ResClearWork;

/* --- loader state (bss 0x9BA378-0x9BB570) --- */
extern LzPacked *g_9ba380[128]; /* 0x9BA380 per slot: packed pack entry (file_getPackEntry), freed once unpacked (confirmed) */
extern ResTexHdr *g_9ba580[128]; /* 0x9BA580 per slot: unpacked resource (file_createUnpackLzTask) (confirmed) */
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
extern ResData *g_9baf68;       /* 0x9BAF68 the loaded demo data (pack entry 0); 0 = none (confirmed) */
extern ResSlot g_9baf70[128];   /* 0x9BAF70 per slot texture state (confirmed: 0x600 bytes cleared by result_initLoadTables) */

/* --- data --- */
extern char g_3dd830[16];       /* 0x3DD830 per result id (g_9bad70): has a pack directory (file name in g_3637a0) (likely) */

#endif
