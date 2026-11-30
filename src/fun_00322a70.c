#include "symbols.h"

typedef struct { int a; signed char b; } Ent322a70;
extern Ent322a70 g_1dcf040[];

/* fun_00322a70 0x322A70, 112 bytes */
/* desc: Frees or clears the three extra pool block slots according to each slot's flag. */
void file_freeExtraBlocks(void)
{
    int i;
    for (i = 0; i < 3; i++) {
        if (g_1dcf040[i].b != 0) {
            heap_freeAndClear((int *)&g_1dcf040[i]);
        } else {
            g_1dcf040[i].a = 0;
        }
    }
}
