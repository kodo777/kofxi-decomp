#include "symbols.h"

typedef struct { char pad[0x124]; char sub[8]; unsigned short flags; } O32a050;
extern void FUN_0032a0a0(char *p);
extern void FUN_0032a110(O32a050 *p);

/* FUN_0032a050 0x32A050, 80 bytes */
int FUN_0032a050(O32a050 *p)
{
    char *s = p->sub;
    if (p->flags & 8) {
        FUN_0032a0a0(s);
    }
    FUN_0032a110(p);
    return 0;
}
