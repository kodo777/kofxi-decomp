#include "symbols.h"
#include "scene.h"

typedef struct F185420Inner { char pad[0x498]; unsigned flags; } F185420Inner;
typedef struct F185420Obj { char pad[0x10]; F185420Inner *inner; } F185420Obj;
typedef struct F185420Arg { char pad[0xdc]; unsigned dc; char pad2[0x498 - 0xe0]; unsigned flags; } F185420Arg;



/* side_getPartnerCallMember 0x185420, 208 bytes */

/* side_getPartnerCallMember 0x185420, 208 bytes */
/* desc: Picks which partner, 0 or 1, answers the call based on member flags. */
int side_getPartnerCallMember(F185420Arg *arg)
{
    int i;
    int n;
    unsigned int s;
    F185420Obj *obj;
    unsigned char *p;
    Side *side;

    if (arg->flags & 0x800000) {
        s = (arg->dc & 0xc) >> 2;
        n = *((unsigned char *)&g_sides[0].b05 + s * 0x248);
        i = 0;
        if (n > 0) {
            side = &g_sides[s];
            p = (unsigned char *)side;
            do {
                obj = (F185420Obj *)side->memberPtr[p[0x28]];
                if (obj != 0 && (obj->inner->flags & 0x800000)) {
                    switch (i) {
                    case 0:
                        return 1;
                    case 1:
                        return 0;
                    }
                    break;
                }
                i++;
                p++;
            } while (i < n);
        }
    }
    return 1;
}
