#include "symbols.h"
#include "divcheck.h"

typedef struct Ctrl { char pad0[0x20]; void *obj; unsigned int unk24; unsigned int unk28; unsigned char tbl[1]; } Ctrl;
typedef struct Node { char pad0[4]; struct Node *next; Ctrl *ctrl; unsigned int cur; unsigned int timer; } Node;
typedef struct Owner { char pad0[0x10]; Node *head; } Owner;

void FUN_0030c110(void *obj, unsigned int i);

/* FUN_0030c2a0 0x30C2A0, 176 bytes */
void FUN_0030c2a0(Owner *o)
{
    Node *n = o->head;
    if (n != 0) {
        do {
            unsigned int f = n->timer / n->ctrl->unk28;
            if (f != n->cur) {
                FUN_0030c110(n->ctrl->obj, n->ctrl->tbl[f]);
                n->cur = f;
            }
            {
                unsigned int t = n->timer + 1;
                n->timer = t;
                if (t >= n->ctrl->unk24 * n->ctrl->unk28) {
                    n->timer = 0;
                }
            }
            n = n->next;
        } while (n != 0);
    }
}
