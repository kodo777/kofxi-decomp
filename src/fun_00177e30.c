#include "symbols.h"

extern char g_9bacf0[];
extern int g_9baf70[][3];
extern int g_9bad78;
extern int heap_arenaAlloc(void *, int);

#pragma push
#pragma opt_propagation off
/* desc: Allocates an entry's transfer buffer from its unpacked header if it does not have one. */
int result_allocVtransBuffer(unsigned short idx) {
    unsigned char *s;
    int *e;
    int n;
    int p;
    int sz = 12;

    if (g_9bacf0[idx] != 0) {
        return 0;
    }
    e = g_9baf70[idx];
    if (e[0] == 0) {
        s = (unsigned char *)g_9ba580[idx];
        n = s[20] * s[21];
        p = heap_arenaAlloc(&g_9bad78, (sz * n + 31) & ~31);
        if (p != 0) {
            e[0] = p;
            e[1] = n;
            e[2] = *(int *)(s + 4);
            return 1;
        }
        return 0;
    }
    return e[2] != 0;
}
#pragma pop
