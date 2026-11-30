#include "symbols.h"

typedef struct SN { int a; struct SN *next; unsigned *key; } SN;
typedef struct SH { SN *head; int pad; } SH;

extern SH g_9eb8a4[];
void heap_splitBlock(SN *a, int n);

/* heap_arenaSplitPack 0x1A5710, 224 bytes */
/* desc: Splits the arena block holding a pack into one block for the offset header and one per entry. */
void heap_arenaSplitPack(int *id, unsigned *p)
{
    unsigned *q;
    unsigned i;
    SN *n;
    unsigned cnt;
    n = g_9eb8a4[*id].head;
    if (n != 0) {
        do {
            if (n->key == p) {
                cnt = p[0];
                q = p + 1;
                heap_splitBlock(n, cnt * 4 + 4);
                if (cnt > 1) {
                    unsigned m;
                    n = n->next;
                    m = cnt - 1;
                    for (i = 0; i < m; i++) {
                        unsigned v = q[0];
                        q++;
                        heap_splitBlock(n, q[0] - v);
                        n = n->next;
                    }
                }
            }
            n = n->next;
        } while (n != 0);
    }
}
