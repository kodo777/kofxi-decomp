#include "symbols.h"
void file_LoadBcccFileReadLoop(int p);

extern int g_9bd3a0;
int FUN_0011c188(int a);
int FUN_0011c3a8(int a, int b, int c, char *d);
int file_findDiscEntry(int path, int *o1, int *o2, int *o3);
void pool_freeBlockCoalesce(int p);

typedef struct S32cdd0 {
    int pad0[1];
    int f4;
    int pad8[7];
    int *f24;
    int pad28[1];
    unsigned char f2c;
    int f30;
    int f34;
    short f38;
    int f3c;
} S32cdd0;

typedef struct A32cdd0 {
    int pad[4];
    S32cdd0 *f10;
} A32cdd0;

/* file_LoadBcccFileTask 0x32CDD0, 320 bytes */
/* desc: First state of the LoadBCCCFile task: looks up the file, allocates a temporary buffer and starts the read. */
void file_LoadBcccFileTask(A32cdd0 *a)
{
    int o1, o2, o3;
    char buf[4];
    S32cdd0 *s;

    if (g_9bd3a0 == 0 && FUN_0011c188(1) != 6) {
        s = a->f10;
        if (file_findDiscEntry((int)&s->f4, &o1, &o2, &o3) < 0) {
            *(int *)1 = 1;
        }
        s->f30 = o3;
        s->f34 = 0;
        switch (s->f2c) {
        case 0:
            if (*s->f24 != 0) {
                pool_freeBlockCoalesce(*s->f24);
                *s->f24 = 0;
            }
            s->f3c = heap_allocFromTop64(0x180000);
            if (s->f3c == 0) return;
            break;
        case 1:
            s->f3c = heap_allocFromTop64(0x180000);
            if (s->f3c == 0) return;
            break;
        default:
            break;
        }
        g_9bd3a0 += 1;
        buf[0] = 30;
        buf[1] = 1;
        buf[2] = 0;
        s->f38 = 0;
        while (FUN_0011c3a8(o1, o3, s->f3c, buf) == 0) {}
        scene_change((SceneFn)file_LoadBcccFileReadLoop, (int)a);
    }
}
