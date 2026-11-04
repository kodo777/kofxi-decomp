#include "symbols.h"

typedef struct NodeB { int f0; struct NodeB *next; unsigned char *rec; } NodeB;
typedef struct NodeK { int f0; struct NodeK *next; unsigned char *data; } NodeK;

extern NodeB *g_headB;
extern int g_1d347a0[];
extern int FUN_003087c0(int *a, unsigned char *b);
extern NodeK *FUN_00308800(int *a, unsigned char *b);
extern int FUN_00308860(int *a, int b);

/* FUN_00308ad0 0x308AD0, 160 bytes */
void FUN_00308ad0(void)
{
    NodeB *n = g_headB;
    if (n != 0) {
        do {
            if (*(int *)(n->rec + 0x28) == 3) {
                *(int *)(n->rec + 0x20) = FUN_00308860(g_1d347a0, *(int *)(FUN_00308800(g_1d347a0, n->rec)->data + 0x60));
            } else {
                *(int *)(n->rec + 0x20) = FUN_003087c0(g_1d347a0, n->rec);
            }
            n = n->next;
        } while (n != 0);
    }
}
