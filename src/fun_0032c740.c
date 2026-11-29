#include "symbols.h"

extern int director_isCtrlDone(unsigned short a, int b);
extern int obj_scriptRequest(char *obj, unsigned short v);

/* fun_0032c740 0x32C740, 80 bytes */
/* desc: Script op that jumps when the director control entry named by the argument reports it is idle or finished. */
int obj_scriptOpJumpIfDirectorDone(unsigned short *p, char *obj)
{
    unsigned short a = p[0];
    if (director_isCtrlDone(p[1], 1)) {
        obj_scriptRequest(obj, a);
    }
    return 2;
}
