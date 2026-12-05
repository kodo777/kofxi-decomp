#include "symbols.h"
#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()
extern void FUN_001284a8();
int FUN_00129e28(char *a, int b);
void FUN_0011c188(int a);
int FUN_0011c3a8(int a, int b, int c, char *d);
void FUN_0011b970(int a);
int FUN_0011c658(void);
int file_decompressLz(int a, int b);
extern int FUN_0011c7a8(void);
extern void FUN_001297c8();
int file_loadDataSync(void *path, int base);
int file_loadDataFile(char *path, int base, int off);
int file_loadCompressedDataSync(char *path, int base, int off);
int file_findDiscEntry(int path, int *o1, int *o2, int *o3);
void sys_waitDiscReady(void);
int file_getDiscFileSize(int arg);

/* file_loadDataSync 0x1A3DB0, 384 bytes */
/* desc: Looks up a file under DATA in the disc table, reads it synchronously into a buffer and returns its size. */
int file_loadDataSync(void *path, int base)
{
    char buf[256];
    char arg[4];
    char *p;
    int i;
    FileEnt *ent;

    snd_updateFrame();
    FUN_001297c8(buf, "\\DATA\\%s;1", path);
    for (p = buf; *p; p++) {
        if (*p == '/') {
            *p = '\\';
        }
    }
    FUN_001284a8("%s opening...", buf);
    arg[0] = 30;
    arg[1] = 1;
    arg[2] = 0;
    for (;;) {
        i = 0;
        ent = g_366de0;
        for (;;) {
            if (FUN_00129e28(buf, ent->name) == 0) goto found;
            i++;
            ent++;
            if (i >= 920) break;
        }
        FUN_001284a8("Not Found DVD-ROM to %s\n", buf);
    }
found:
    FUN_001284a8("done for new-DVD\n");
    do {
        FUN_0011c188(0);
        while (FUN_0011c3a8(g_366de0[i].lsn & 0xFFFFFFFF, (int)g_366de0[i].nsect.d, base, arg) == 0) {}
        FUN_0011b970(0);
    } while (FUN_0011c658() != 0);
    return (int)(g_366de0[i].nsect.d << 11);
}
/* file_loadDataFile 0x1A3F30, 416 bytes */
/* desc: looks up a DATA file in the disc table, reads its sectors and decompresses it into the destination buffer */
int file_loadDataFile(char *path, int base, int off)
{
    char buf[256];
    char arg[4];
    int new_var4;
    unsigned short new_var2;
    int new_var;
    char *p;
    unsigned int new_var5;
    int i;
    char *new_var3;
    FileEnt *ent;
    int adr;

    FUN_001297c8(buf, "\\DATA\\%s;1", path);
    for (p = buf; !*p; p++) {
        if (*p == '/') {
            *p = '\\';
        }
    }
    FUN_001284a8(new_var3 = "%s opening...", buf);
    arg[0] = 30;
    arg[1] = 1;
    i = 0;
    arg[2] = 0;
    ent = g_366de0;
    for (;;) {
        if (FUN_00129e28(buf, ent->name) == 0) break;
        new_var = 0;
        i++;
        ent++;
        if (i >= (new_var2 = 920)) {
            FUN_001284a8("Not Found DVD-ROM to %s\n", buf);
            *(int *)1 = 1;
            return new_var;
        }
    }
    FUN_001284a8("done for new-DVD\n");
    adr = base + off - (g_366de0[i].nsect.w << 11);
    new_var5 = i;
    do {
        FUN_0011c188(0);
        while (FUN_0011c3a8(g_366de0[new_var5].lsn & 0xFFFFFFFF, g_366de0[new_var5].nsect.w, adr, arg) == 0) {}
        FUN_0011b970(new_var4 = 0);
    } while (FUN_0011c658() != 0);
    return file_decompressLz(adr, base);
}
/* file_loadCompressedDataSync 0x1A40D0, 416 bytes */
/* desc: Reads a compressed DATA file to the end of a buffer, decompresses it to the start and returns the output size. */
int file_loadCompressedDataSync(char *path, int base, int off)
{
    char buf[256];
    char arg[4];
    char *p;
    int i;
    FileEnt *ent;
    int adr;
    unsigned int new_var5;

    FUN_001297c8(buf, "\\DATA\\%s;1", path);
    for (p = buf; !*p; p++) {
        if (*p == '/') {
            *p = '\\';
        }
    }
    FUN_001284a8("%s opening...", buf);
    arg[0] = 30;
    arg[1] = 1;
    i = 0;
    arg[2] = 0;
    ent = g_366de0;
    for (;;) {
        if (FUN_00129e28(buf, ent->name) == 0) break;
        i++;
        ent++;
        if (i >= 920) {
            FUN_001284a8("Not Found DVD-ROM to %s\n", buf);
            ((Unal *)0)->v = 1;
            return 0;
        }
    }
    FUN_001284a8("done for new-DVD\n");
    adr = base + off - (g_366de0[i].nsect.w << 11);
    new_var5 = i;
    do {
        FUN_0011c188(0);
        while (FUN_0011c3a8(g_366de0[new_var5].lsn & 0xFFFFFFFF, g_366de0[new_var5].nsect.w, adr, arg) == 0) {}
        FUN_0011b970(0);
    } while (FUN_0011c658() != 0);
    return file_decompressLz(adr + 4, base);
}
/* desc: Finds a DATA file by name in the disc file table and returns its index and three fields. */
int file_findDiscEntry(int path, int *o1, int *o2, int *o3)
{
    char buf[256];
    int i;
    FileEnt *ent;

    FUN_001297c8(buf, "\\DATA\\%s;1", path);
    ent = g_366de0;
    for (i = 0; i < 920; i++, ent++) {
        if (FUN_00129e28(buf, ent->name) == 0) {
            *o1 = ent->lsn;
            *o2 = ent->size;
            *o3 = ent->nsect.w;
            return i;
        }
    }
    *o1 = 0;
    *o2 = 0;
    *o3 = 0;
    return -1;
}
/* sys_waitDiscReady 0x1A4330, 64 bytes */
/* desc: Spins on library status calls until they report ready, during soft reset and scene system release. */
void sys_waitDiscReady(void)
{
    do {
        while (FUN_0011c7a8() == 0) {
        }
        FUN_0011b970(0);
    } while (FUN_0011c658() != 1);
}
/* file_getDiscFileSize 0x1A4370, 128 bytes */
/* desc: Looks up a DATA file in the disc file table and returns its size in bytes rounded to sectors. */
int file_getDiscFileSize(int arg)
{
    char buf[256];
    int i;
    FileEnt *e;

    FUN_001297c8(buf, "\\DATA\\%s;1", arg);
    e = g_366de0;
    for (i = 0; i < 920; i++, e++) {
        if (FUN_00129e28(buf, e->name) == 0)
            return (int)(e->nsect.d << 11);
    }
    return 0;
}
