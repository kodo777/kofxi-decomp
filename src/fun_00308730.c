#include "symbols.h"

typedef struct Tree308730 {
    int f0;
    struct Tree308730 *right;
    struct Tree308730 *left;
    int fc;
    char *name;
} Tree308730;

int FUN_00129e28(char *a, char *b);

/* FUN_00308730 0x308730, 144 bytes */
Tree308730 *FUN_00308730(Tree308730 *node, char *key)
{
    Tree308730 *r;
    if (FUN_00129e28(node->name, key) == 0) {
        return node;
    }
    if (node->left != 0) {
        r = FUN_00308730(node->left, key);
        if (r != 0) return r;
    }
    if (node->right != 0) {
        r = FUN_00308730(node->right, key);
        if (r != 0) return r;
    }
    return 0;
}
