#include "symbols.h"

extern char s_3e6860[];
struct SceneEnt { int name; int pad[5]; long long v; };
extern struct SceneEnt g_366de0[];
extern void FUN_001297c8();
extern int FUN_00129e28();

/* FUN_001a4370 0x1A4370, 128 bytes */
int FUN_001a4370(int arg)
{
    char buf[256];
    int i;
    struct SceneEnt *e;

    FUN_001297c8(buf, s_3e6860, arg);
    e = g_366de0;
    for (i = 0; i < 920; i++, e++) {
        if (FUN_00129e28(buf, e->name) == 0)
            return (int)(e->v << 11);
    }
    return 0;
}
