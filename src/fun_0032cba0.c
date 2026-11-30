#include "symbols.h"

extern void FUN_001284a8(char *, ...);
extern int file_decompressLzChunk(int, int, int, char *);
extern void pool_freeBlockCoalesce(int p);

typedef struct Ctx {
    char pad0[4];
    char name[0x24];
    int *p28;
    int pad2c;
    int v30;
    char pad34[4];
    unsigned short cnt;
    char pad3a[2];
    int f3c;
    int f40;
    int f44;
    char f48[1];
} Ctx;

/* file_LoadBcccFileDecodeLoop 0x32CBA0, 176 bytes */
/* desc: State of the LoadBCCCFile task that processes the loaded data in 0x40000-byte steps until done, then frees the temporary
 * buffer. */
void file_LoadBcccFileDecodeLoop(int *arg)
{
    Ctx *c = (Ctx *)arg[4];
    int r;
    c->cnt++;
    r = file_decompressLzChunk(c->f40, c->f44, 0x40000, c->f48);
    if (r < 0) {
        r = -r;
        c->f40 += 0x40000;
        c->f44 += r;
    } else {
        if (c->p28 != 0) {
            *c->p28 = c->v30;
        }
        FUN_001284a8(s_4045d0, c->name, c->cnt);
        pool_freeBlockCoalesce(c->f3c);
        task_destroy(arg);
    }
}
