#include "symbols.h"

/* result_getClearState 0x178460, 16 bytes */
/* desc: Returns the progress state of the demo clear task (0 not started, 5 done). */
signed char result_getClearState(void)
{
    return *(signed char *)&g_9bace8;
}
