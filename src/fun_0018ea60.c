#include "symbols.h"
extern void file_buildCharaUniPath(void *a, int n);
extern int file_getPackEntry(int, int);
extern int file_loadDataSync(void *a, int b);
extern void file_parseCharResSections(int a, int b);

#define F78(s) (*(int *)((char *)&g_charRes[0].f78 + (unsigned char)(s) * 0x98))

/* file_loadCharResNow 0x18EA60, 512 bytes */
/* desc: Loads one character's resource file into a free resource slot in a single call, using pack entries or cached data where
 * available. */
int file_loadCharResNow(int a)
{
    char buf[64];
    unsigned short id;
    int s;
    unsigned char *slot;
    int r;

    s = file_findFreeCharResSlot() & 0xff;
    id = a;
    slot = &g_charSlot[id];
    if (*slot != 0xFF) {
        return 1;
    }
    g_9bbc40[id] = s;
    file_buildCharaUniPath(buf, id);
    if (id == 48) {
        F78(s) = file_getPackEntry(5, 12);
    } else if (id == 49) {
        F78(s) = file_getPackEntry(5, 13);
    } else if (id == 40) {
        F78(s) = file_getPackEntry(5, 11);
    } else {
        r = file_findCachedCharaData(id);
        if (r != 0) {
            F78(s) = heap_relocateBlock(r);
            file_freeCachedCharaData(id);
        } else {
            F78(s) = heap_allocFirstFit64(0x183800);
            file_loadDataSync(buf, F78(s));
        }
    }
    file_parseCharResSections(a, s);
    *slot = s;
    g_charResCount++;
    return 1;
}
