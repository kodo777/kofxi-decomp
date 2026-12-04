/* Disc file table at 0x366DE0: 920 entries of 0x20 bytes (struct pass T3, docs/PASS-PLAN.md).
 * Users: file_loadDataSync, file_loadDataFile, file_loadCompressedDataSync, file_findDiscEntry, file_getDiscFileSize
 * (0x1A3DB0-0x1A43F0). Each looks an entry up by comparing "DATA\..." paths with FUN_00129e28(buf, name). */
#ifndef DISCFILE_H
#define DISCFILE_H
typedef struct FileEnt {
    int name;                  /* 0x00 path string address, compared with FUN_00129e28 (confirmed use; type int as the callers pass it) */
    int unk04;                 /* 0x04 never read */
    int lsn;                   /* 0x08 first argument of the read call FUN_0011c3a8: start sector (likely) */
    int unk0C;                 /* 0x0C never read */
    int size;                  /* 0x10 returned by file_findDiscEntry as the second field: byte size (guess) */
    int unk14;                 /* 0x14 never read */
    union {                    /* 0x18 sector count: second argument of FUN_0011c3a8; size in bytes = n << 11 (likely) */
        int w;                 /* read with lw (file_loadDataFile, file_loadCompressedDataSync, file_findDiscEntry) */
        long long d;           /* read with ld (file_loadDataSync, file_getDiscFileSize) */
    } nsect;
} FileEnt;

typedef char FileEnt_size_check[sizeof(FileEnt) == 0x20 ? 1 : -1];

extern FileEnt g_366de0[920];  /* 0x366DE0 */
#endif
