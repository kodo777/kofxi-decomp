#include "symbols.h"

typedef struct { char pad[0x124]; char sub[8]; unsigned short flags; } O32a050;
extern void obj_animLoad(char *p);
extern void obj_animStep(O32a050 *p);

/* obj_animUpdate 0x32A050, 80 bytes */
/* desc: Loads a requested animation if flagged and then advances the object's animation. */
int obj_animUpdate(O32a050 *p)
{
    char *s = p->sub;
    if (p->flags & 8) {
        obj_animLoad(s);
    }
    obj_animStep(p);
    return 0;
}
