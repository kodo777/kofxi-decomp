#include "symbols.h"
#include "divcheck.h"

typedef struct Ctrl { char pad0[0x24]; unsigned int unk24; unsigned int unk28; } Ctrl;
typedef struct Node { char pad0[4]; struct Node *next; Ctrl *ctrl; unsigned int cur; unsigned int timer; } Node;
typedef struct Owner { char pad0[0xC]; Node *head; } Owner;

void FUN_0030bf50(Node *n, int idx);

/* FUN_0030c060 0x30C060, 176 bytes */
void FUN_0030c060(Owner *o)
{
    Node *n = o->head;
    if (n != 0) {
        do {
            unsigned int f = n->timer / n->ctrl->unk28;
            if (f != n->cur) {
                FUN_0030bf50(n, f);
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
