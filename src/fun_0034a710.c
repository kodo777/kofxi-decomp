#include "symbols.h"

extern int net_compareWideStrings(void *, void *);

/* FUN_0034a710 0x34A710, 192 bytes */
int FUN_0034a710(int kind, void *name)
{
    int i;
    switch (kind) {
    case 0:
        for (i = 0; i < 20; i++) {
            if (net_compareWideStrings(name, &g_9bef90[i]) == 0)
                return i;
        }
        break;
    case 1:
        for (i = 0; i < 20; i++) {
            if (net_compareWideStrings(name, &g_9bece0[i]) == 0)
                return i;
        }
        break;
    }
    return -1;
}
