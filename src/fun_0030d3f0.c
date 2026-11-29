#include "symbols.h"

typedef struct Inner {
    char pad0[0x20];
    void *unk20;
    unsigned int unk24;
    int unk28;
} Inner;

typedef struct Node {
    char pad0[4];
    struct Node *next;
    Inner *inner;
    unsigned int cnt;
} Node;

typedef struct Owner {
    char pad0[0x1c];
    Node *head;
} Owner;

extern void stage_stopAnimNode(void *, void *, int, unsigned int);
extern void stage_stopAnimEntry(void *, void *, int, unsigned int);

/* desc: Counts up each pending stop timer and stops the target's animation once its delay is reached. */
void stage_updateAnimStopTimers(Owner *o) {
    Node *n = o->head;
    if (n != 0) {
        do {
            if (n->cnt != -1) {
                unsigned int c = n->cnt + 1;
                Inner *i = n->inner;
                unsigned int a3;
                int a2;
                n->cnt = c;
                a3 = i->unk24;
                if (c >= a3) {
                    a2 = i->unk28;
                    if (a2 == 3) {
                        stage_stopAnimEntry(o, i->unk20, a2, a3);
                    } else {
                        stage_stopAnimNode(o, i->unk20, a2, a3);
                    }
                    n->cnt = -1;
                }
            }
            n = n->next;
        } while (n != 0);
    }
}
