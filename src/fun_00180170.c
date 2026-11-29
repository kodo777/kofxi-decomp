#include "symbols.h"

/* actor_clearContactRequests 0x180170, 32 bytes */
/* desc: Clears the two pending request byte groups at actor+0x35C and +0x36C after the contact handlers have consumed them. */
void actor_clearContactRequests(char *p)
{
    p[860] = 0;
    p[861] = 0;
    p[863] = 0;
    p[876] = 0;
    p[877] = 0;
    p[879] = 0;
}
