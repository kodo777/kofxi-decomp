#include "symbols.h"


/* bullet_deleteControlTask 0x1649D0, 80 bytes */
/* desc: clears the side wc0 slot and deletes the control task */
void bullet_deleteControlTask(char *arg0)
{
    char *p = *(char **)(arg0 + 0x10);
    unsigned int idx = (*(unsigned int *)(p + 0xdc) & 0xc) >> 2;
    g_sides[idx].wc0[*(unsigned char *)(p + 0x5e4)] = 0;
    FUN_00155ca0(arg0);
}
