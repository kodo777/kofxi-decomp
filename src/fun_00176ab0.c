#include "symbols.h"

extern int result_allocResIndexTable(char *p);

/* result_buildResIndexTable 0x176AB0, 48 bytes */
/* desc: Allocates and fills the resource index table from a demo script. */
void result_buildResIndexTable(char *a)
{
    result_fillResIndexTable(a, result_allocResIndexTable(a));
}
