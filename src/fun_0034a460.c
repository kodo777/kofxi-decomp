#include "symbols.h"

extern int net_compareWideStrings(void *, void *);
extern char g_1dfbdd0[];

/* net_isNameInList 0x34A460 */
/* desc: Returns 1 if the given wide string matches any of n 0x20-byte entries in the name list, else 0. */
int net_isNameInList(int n, void *p)
{
    int i = 0;
    if (n > 0) {
        char *q = g_1dfbdd0;
        do {
            if (net_compareWideStrings(p, q) == 0)
                return 1;
            i++;
            q += 0x20;
        } while (i < n);
    }
    return 0;
}
