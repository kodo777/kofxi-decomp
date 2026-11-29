#include "symbols.h"

extern short g_9bad70;

/* result_setId 0x1785C0, 16 bytes */
/* desc: Stores the demo id passed to result_createTask. */
void result_setId(short v)
{
    g_9bad70 = v;
}
