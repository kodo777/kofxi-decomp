#include "symbols.h"

typedef struct {
    char unk0[0x10];
    int unk10;
} Sub30bc40;

typedef struct {
    char unk0[0x40];
    Sub30bc40 *unk40;
    char unk44[8];
    int unk4C;
    int unk50;
} Data30bc40;

typedef struct Node30bc40 {
    int unk0;
    struct Node30bc40 *next;
    struct Node30bc40 *child;
    char unkC[8];
    Data30bc40 *data;
} Node30bc40;

extern void FUN_0030bb90(int, int, int);

/* FUN_0030bc40 0x30BC40, 128 bytes */
void FUN_0030bc40(int *a0, Node30bc40 *node)
{
    Data30bc40 *d = node->data;
    if (d != 0 && d->unk4C != 0) {
        FUN_0030bb90(d->unk40->unk10, d->unk50, d->unk4C);
    }
    if (node->child != 0) {
        FUN_0030bc40(a0, node->child);
    }
    if (node->next != 0) {
        FUN_0030bc40(a0, node->next);
    }
}
