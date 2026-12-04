#include "symbols.h"

int FUN_00129e28(char *a, int b);
extern char s_3e6860[];

/* desc: Finds a DATA file by name in the disc file table and returns its index and three fields. */
int file_findDiscEntry(int path, int *o1, int *o2, int *o3)
{
    char buf[256];
    int i;
    FileEnt *ent;

    FUN_001297c8(buf, s_3e6860, path);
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
