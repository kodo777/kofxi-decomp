#include "symbols.h"
#include "actor.h"

extern unsigned char g_9bbb60;
typedef short (*CheckFn)(void *);
extern CheckFn g_tbl363fe0[];
extern CheckFn g_tbl364040[];
extern CheckFn g_tbl364060[];

/* actor_runPartnerStateChecks 0x18AFA0, 208 bytes */
/* desc: Picks a check table by the partner's state flags and returns the first state id that is not -1. */
int actor_runPartnerStateChecks(char *p)
{
    int i;
    int n;
    CheckFn *tbl;
    short r;

    if (((Actor *)p)->flags494 & 1) {
        n = 6;
        tbl = g_tbl364060;
    } else if (((Actor *)p)->state & 0x20000) {
        n = 8;
        tbl = g_tbl364040;
    } else {
        n = 21;
        tbl = g_tbl363fe0;
    }
    for (i = 0; i < n; i++, tbl++) {
        g_9bbb60 = i;
        r = (*tbl)(p);
        if (r != -1)
            return r;
    }
    return -1;
}
