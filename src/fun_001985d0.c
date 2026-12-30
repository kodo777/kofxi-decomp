#include "symbols.h"


extern char s_3de988[];
extern void *heap_arenaAlloc(void *, unsigned);
extern void file_unpackLzTask(void);
extern void *mem_setBlocks32(void *p, int v, int n);

/* file_createUnpackLzTask 0x1985D0, 224 bytes */
typedef struct H1985d0 { int sz; char data[1]; } H1985d0;
#pragma push
#pragma opt_propagation off
/* desc: Allocates the output from an arena and creates the task that LZ-decompresses the data into it over several frames; returns
 * the output block. */
void *file_createUnpackLzTask(H1985d0 *a0, int a1, void *a2, int a3)
{
    int b = a1;
    int d = a3;
    H1985d0 *h = a0;
    int s0 = h->sz;
    unsigned n = (s0 + 32) & ~31;
    void *v = heap_arenaAlloc(a2, n);
    if (v) {
        char *p;
        g_9bd4b0 = 0;
        mem_setBlocks32(v, 0, n >> 5);
        p = task_create(file_unpackLzTask, s_3de988, 255, 28, 0)->work;
        p[0] = 0;
        *(int *)(p + 4) = s0;
        *(char **)(p + 8) = h->data;
        *(void **)(p + 12) = v;
        *(int *)(p + 16) = b;
        *(int *)(p + 24) = d;
        g_9baf65 = 0;
    } else {
        return 0;
    }
    return v;
}
#pragma pop
