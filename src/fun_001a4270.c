#include "symbols.h"

int FUN_00129e28(char *a, int b);
extern char s_3e6860[];
struct F1A42 { int f0; int p4; int f8; int pc; int f10; int p14; int f18; int p1c; };
extern struct F1A42 g_366de0[920];

/* desc: Finds a DATA file by name in the disc file table and returns its index and three fields. */
int file_findDiscEntry(int path, int *o1, int *o2, int *o3)
{
    char buf[256];
    int i;
    struct F1A42 *ent;

    FUN_001297c8(buf, s_3e6860, path);
    ent = g_366de0;
    for (i = 0; i < 920; i++, ent++) {
        if (FUN_00129e28(buf, ent->f0) == 0) {
            *o1 = ent->f8;
            *o2 = ent->f10;
            *o3 = ent->f18;
            return i;
        }
    }
    *o1 = 0;
    *o2 = 0;
    *o3 = 0;
    return -1;
}
