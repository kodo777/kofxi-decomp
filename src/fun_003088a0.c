#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal3088a0;
#pragma pack()

typedef struct Rec3088a0 { char pad[0x40]; int f40; int f44; int f48; } Rec3088a0;
typedef struct Lst3088a0 { struct Lst3088a0 *prev; struct Lst3088a0 *next; Rec3088a0 *rec; } Lst3088a0;
typedef struct Slot3088a0 { char pad[0x10]; int f10; int f14; char pad2[0xa8]; } Slot3088a0;

extern char g_1d347a0[];
extern Slot3088a0 g_nodes307c60[];
extern int g_nodes2_307c60;
extern int stage_findNode(char *a, void *b);
extern int stage_findChildByName(char *a, int b, int c);
extern int list_getLast(int a);

/* desc: Resolves the names in the third section records and the object records into node pointers. */
void stage_resolveObjectAndSection3Nodes(void)
{
    Lst3088a0 *n;
    Slot3088a0 *s;
    int a;
    n = (Lst3088a0 *)g_1d347a8;
    if (n != 0) {
        do {
            n->rec->f40 = stage_findNode(g_1d347a0, n->rec);
            n->rec->f44 = stage_findNode(g_1d347a0, (char *)n->rec + 0x20);
            n->rec->f48 = list_getLast(n->rec->f40);
            n = n->next;
        } while (n != 0);
    }
    a = g_nodes2_307c60;
    s = g_nodes307c60;
    if (a != 0) {
        do {
            s->f14 = stage_findChildByName(g_1d347a0, a, 0);
            if (stage_findChildByName(g_1d347a0, s->f10, 1) != 0) {
                ((Unal3088a0 *)0)->v = 1;
            }
            s++;
            a = s->f10;
        } while (a != 0);
    }
}
