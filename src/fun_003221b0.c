/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_003221b0 FUN_003221b0_shared_h
#define g_1dcf028 g_1dcf028_shared_h
#define g_1dcf018 g_1dcf018_shared_h
#define g_1dcf010 g_1dcf010_shared_h
#define g_1dcd810 g_1dcd810_shared_h
#include "symbols.h"
#undef FUN_003221b0
#undef g_1dcf028
#undef g_1dcf018
#undef g_1dcf010
#undef g_1dcd810

/* a loaded bank: its data and whether the whole of it was registered */
typedef struct {
    int *data;
    char loaded;
} Slot3221b0;
/* a registered entry, 24 bytes (the shared T_1dcd810 with the pointer typed) */
typedef struct {
    int *a;
    int b;
    short c;
    int d;
    short e;
    int f;
} Entry3221b0;
extern int g_1dcf028[3];
extern Slot3221b0 g_1dcf040[3];
extern int g_1dcf018[3];
extern unsigned short g_1dcf010;
extern Entry3221b0 g_1dcd810[256];

/* FUN_003221b0 0x3221B0, 1072 bytes */
/* desc: Registers the entries of bank data (a count, then 24-bit offsets) from start on into g_1dcd810 with the three given words, and
 * records the bank in slot: its data, its first entry index and its count. */
void FUN_003221b0(int *data, int start, int b, int d, int f, int slot, int count)
{
    int i;
    int k;
    int n;
    int base;
    int w;
    int off;

    base = (int)data;
    g_1dcf040[slot].data = data;
    g_1dcf040[slot].loaded = 1;
    g_1dcf028[slot] = g_1dcf010;
    g_1dcf018[slot] = count;
    n = *data++;
    if (start > n) {
        start = n;
    }
    for (i = start; i < n; i++) {
        w = data[i];
        off = w & 0xFFFFFF;
        k = g_1dcf010;
        g_1dcd810[k].a = (int *)(base + off);
        g_1dcd810[k].f = f;
        g_1dcd810[k].b = b;
        g_1dcd810[k].d = d;
        g_1dcf010++;
    }
}
