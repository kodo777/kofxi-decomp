#include "symbols.h"

extern int side_getPointActor(int p);
extern unsigned char s_3dc770[];

/* com_setGuardTarget 0x13CD80, 160 bytes */
/* desc: Records the attacker being guarded and a guard height class derived from its attack. */
void com_setGuardTarget(char *a0, char *a1)
{
    if (a1 == 0) {
        a1 = (char *)side_getPointActor(*(int *)(a0 + 220));
        if (a1 == 0) return;
    }
    g_415cb0 = (int)a1;
    {
        int t = s_3dc770[(unsigned char)a1[516]];
        switch (t) {
        case 1:
        case 2:
        case 3:
            g_415cb8 = 1;
            break;
        case 4:
            g_415cb8 = 2;
            break;
        default:
            g_415cb8 = 1;
            break;
        }
    }
}
