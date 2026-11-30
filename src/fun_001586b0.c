#include "symbols.h"

extern void FUN_0014e3f0(int, int);
extern int side_getPointActor(int);
extern int side_getMemberActor(int);
extern void fx_deleteTask(void *);

typedef struct E1586b0 { int v; int pad[8]; } E1586b0;
extern E1586b0 g_9b4084[];
extern E1586b0 g_9b4088[];

/* fx_issueCodeTask 0x1586B0, 336 bytes */
/* desc: one-shot task: passes a stored or per-side code to FUN_0014e3f0 for the actor, then deletes itself */
void fx_issueCodeTask(char *a0)
{
    unsigned char *s1;
    char *s0 = *(char **)(a0 + 16);
    s1 = (unsigned char *)side_getPointActor(*(int *)(s0 + 0xdc));

    if (s1[0x4f0] & 0x80) {
        FUN_0014e3f0(g_9b4088[(*(unsigned *)(s0 + 0xdc) & 0xc) >> 2].v, (int)s1);
        switch (*(unsigned char *)&g_9b4088[(*(unsigned *)(s0 + 0xdc) & 0xc) >> 2]) {
        case 15:
            FUN_0014e3f0(0x110, (int)s1);
            break;
        case 18:
            FUN_0014e3f0(0x113, (int)s1);
            break;
        default:
            break;
        }
    } else if (*(int *)(s0 + 0x5a0) == -1) {
        FUN_0014e3f0(g_9b4084[(*(unsigned *)(s0 + 0xdc) & 0xc) >> 2].v, (int)s1);
    } else {
        FUN_0014e3f0(*(int *)(s0 + 0x5a0), side_getMemberActor(*(int *)(s0 + 0xdc)));
    }
    fx_deleteTask(a0);
}
