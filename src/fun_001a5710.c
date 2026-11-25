#include "symbols.h"

typedef struct SN { int a; struct SN *next; unsigned *key; } SN;
typedef struct SH { SN *head; int pad; } SH;

extern SH g_9eb8a4[];
void FUN_001a56a0(SN *a, int n);

/* FUN_001a5710 0x1A5710, 224 bytes */
void FUN_001a5710(int *id, unsigned *p)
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
                FUN_001a56a0(n, cnt * 4 + 4);
                if (cnt > 1) {
                    unsigned m;
                    n = n->next;
                    m = cnt - 1;
                    for (i = 0; i < m; i++) {
                        unsigned v = q[0];
                        q++;
                        FUN_001a56a0(n, q[0] - v);
                        n = n->next;
                    }
                }
            }
            n = n->next;
        } while (n != 0);
    }
}
