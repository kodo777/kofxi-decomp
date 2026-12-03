#include "symbols.h"

extern int net_compareWideStrings(void *, void *);

typedef struct {
    char pad[2];
    char name[32];
} Rec34a7d0;

/* net_isRecentEntryUnique 0x34A7D0, 208 bytes */
/* desc: Returns true if a recent entry's name matches no earlier entry and is not the player's own. */
int net_isRecentEntryUnique(long n)
{
    int i;
    Rec34a7d0 *t;
    for (i = 0; i < n; i++) {
        t = (Rec34a7d0 *)g_3d4098;
        if (net_compareWideStrings(t[(int)n].name, t[i].name) == 0)
            return 0;
    }
    return net_compareWideStrings(s_9e9510, g_3d4098 + (int)n * 0x22 + 2) != 0;
}
