#include "symbols.h"

typedef struct Info {
    char pad[0x20];
    unsigned int flags;
    unsigned int bits;
} Info;

typedef struct Node {
    char pad0[4];
    struct Node *next;
    struct Node *child;
    char pad1[4];
    Info *info;
} Node;

extern int g_1d33dc0[];
extern int g_1d33ba8;
extern int g_1d33bc0[];
extern int g_1d320c0;
extern void stage_collectDrawSubtree(int a, Node *n, unsigned int mask);

/* stage_collectDrawNodes 0x30A620, 272 bytes */
/* desc: Walks a node and its siblings, entering those matching the layer mask into the opaque or blended draw table. */
void stage_collectDrawNodes(int a, Node *n, unsigned int mask)
{
    Info *info = n->info;
    if (mask & info->flags) {
        unsigned int b = info->bits;
        if (b & 0x3000000) {
            int i = b & 0xffffff;
            g_1d34520[i] = (int)n;
            g_1d33bc0[i] = g_1d320c0;
            g_1d33bb0++;
        } else {
            g_1d33dc0[b & 0xffffff] = (int)n;
            g_1d33ba8++;
        }
    }
    if (n->child) stage_collectDrawSubtree(a, n->child, mask);
    if (n->next) stage_collectDrawNodes(a, n->next, mask);
}
