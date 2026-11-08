/* NON-MATCHING best attempt: interrupted run, never verified */
#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal3088a0;
#pragma pack()

typedef struct Rec3088a0 { char pad[0x40]; int f40; int f44; int f48; } Rec3088a0;
typedef struct Lst3088a0 { struct Lst3088a0 *prev; struct Lst3088a0 *next; Rec3088a0 *rec; } Lst3088a0;
typedef struct Slot3088a0 { char pad[0x10]; int f10; int f14; char pad2[0xb0]; } Slot3088a0;

extern char g_1d347a0[];
extern Slot3088a0 g_nodes307c60[];
extern int FUN_003087c0(char *a, void *b);
extern int FUN_00307a00(char *a, int b, int c);
extern int list_getLast(int a);

void FUN_003088a0(void)
{
    Lst3088a0 *n;
    Slot3088a0 *s;
    n = (Lst3088a0 *)g_1d347a8;
    if (n != 0) {
        do {
            n->rec->f40 = FUN_003087c0(g_1d347a0, n->rec);
            n->rec->f44 = FUN_003087c0(g_1d347a0, (char *)n->rec + 0x20);
            n->rec->f48 = list_getLast(n->rec->f40);
            n = n->next;
        } while (n != 0);
    }
    s = g_nodes307c60;
    if (s->f10 != 0) {
        do {
            s->f14 = FUN_00307a00(g_1d347a0, s->f10, 0);
            if (FUN_00307a00(g_1d347a0, s->f10, 1) != 0) {
                ((Unal3088a0 *)0)->v = 1;
            }
            s++;
        } while (s->f10 != 0);
    }
}
