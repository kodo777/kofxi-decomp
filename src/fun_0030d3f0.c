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

extern void FUN_0030d380(void *, void *, int, unsigned int);
extern void FUN_0030d3d0(void *, void *, int, unsigned int);

void FUN_0030d3f0(Owner *o) {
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
                        FUN_0030d3d0(o, i->unk20, a2, a3);
                    } else {
                        FUN_0030d380(o, i->unk20, a2, a3);
                    }
                    n->cnt = -1;
                }
            }
            n = n->next;
        } while (n != 0);
    }
}
