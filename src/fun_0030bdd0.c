#include "symbols.h"

typedef struct Node Node;
typedef struct Sub { char pad0[0x10]; int f10; } Sub;
typedef struct Aux {
    char pad0[0x40];
    Sub *p40;
    char pad44[4];
    char *p48;
    int f4c;
    int f50;
} Aux;
struct Node {
    char pad0[4];
    Node *next;
    Node *child;
    char pad0c[8];
    Aux *aux;
    char pad18[8];
    char m20[0x40];
    char m60[0x40];
};

extern void FUN_00103690(void *, void *);
extern void FUN_0030bcc0(int, void *, int, int);

/* FUN_0030bdd0 0x30BDD0, 304 bytes */
void FUN_0030bdd0(int a, Node *n)
{
    Aux *x = n->aux;
    if (x != 0 && x->f4c != 0) {
        char r[64];
        char m[64];
        char u[64];
        char v[64];
        char w[64];
        char t[64];
        FUN_00103690(m, (char *)x->p40 + 0x20);
        FUN_00103418(u, m, x->p48 + 0x20);
        FUN_00103690(m, x->p48 + 0x20);
        FUN_00103418(v, m, n->m20);
        FUN_00103690(m, n->m60);
        FUN_00103418(w, m, x->p48 + 0x60);
        FUN_00103690(t, u);
        FUN_00103418(r, u, v);
        FUN_00103418(r, r, w);
        FUN_00103418(r, r, t);
        FUN_0030bcc0(x->p40->f10, r, x->f50, x->f4c);
    }
    if (n->child != 0) FUN_0030bdd0(a, n->child);
    if (n->next != 0) FUN_0030bdd0(a, n->next);
}
