/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1dcf028 g_1dcf028_shared_h
#define g_1dcf018 g_1dcf018_shared_h
#define g_1dcf010 g_1dcf010_shared_h
#define g_1dcd810 g_1dcd810_shared_h
#include "symbols.h"
#undef g_1dcf028
#undef g_1dcf018
#undef g_1dcf010
#undef g_1dcd810

/* a loaded bank: its data and whether the whole of it was registered */
typedef struct {
    int *data;
    char loaded;
} Slot3225e0;
/* a registered entry, 24 bytes (the shared T_1dcd810 with the pointer typed) */
typedef struct {
    int *a;
    int b;
    short c;
    int d;
    short e;
    int f;
} Entry3225e0;
extern int g_1dcf028[3];
extern Slot3225e0 g_1dcf040[3];
extern int g_1dcf018[3];
extern unsigned short g_1dcf010;
extern Entry3225e0 g_1dcd810[256];

/* FUN_003225e0 0x3225E0, 1168 bytes */
/* desc: As director_registerSpriteBank for banks whose entry words also carry two 4-bit fields; the slot counts as loaded only when registered from 0. */
void FUN_003225e0(int *data, int start, int b, int slot, int count)
{
    int i;
    int k;
    int n;
    unsigned int base;
    int w;
    unsigned int off;
    int o2;
    int o1;

    base = (int)data;
    g_1dcf040[slot].data = data;
    if (start == 0) {
        g_1dcf040[slot].loaded = 1;
    } else {
        g_1dcf040[slot].loaded = 0;
    }
    g_1dcf028[slot] = g_1dcf010;
    g_1dcf018[slot] = count;
    n = *data++;
    w = data[start];
    o1 = w & 0xFFFFFF;
    w = *(data + start + 1);
    o2 = w & 0xFFFFFF;
    for (i = start + 2; i < n; i++) {
        w = data[i];
        off = w & 0xFFFFFF;
        k = g_1dcf010;
        g_1dcd810[k].a = (int *)(base + off);
        g_1dcd810[k].f = base + o2 + 2;
        g_1dcd810[k].b = b;
        g_1dcd810[k].d = base + o1 + 2;
        g_1dcf010++;
    }
}
