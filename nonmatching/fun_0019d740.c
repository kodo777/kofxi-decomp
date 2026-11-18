/* NON-MATCHING best attempt: best 2.0%: only prologue/first loop written; 5KB menu/scene-select state machine with ~8 nested jump tables (0x3df2c0.. 17-entry on g_9cda08, 6-entry on FUN_0019ef10 result) and ~19 scene_change calls, m2c cannot draft it (jump table). Needs a full manual reconstruction of the switch on g_sceneId (0x30a..) and the duplicated mode blocks; not attempted beyond skeleton */
#include "symbols.h"

extern unsigned char FUN_0018a1c0(void);
extern unsigned short g_9cdab0;
extern void FUN_001a0910(void);
extern void FUN_001a0ad0(void);

/* FUN_0019d740 0x19D740, 5024 bytes - partial attempt: prologue + first dispatch only */
void FUN_0019d740(int p)
{
    unsigned char m;
    unsigned char i;
    FUN_001a0cf0();
    m = FUN_0018a1c0();
    for (i = 0; i < 4; i++) {
        if (!((m & 3) & (1 << i)))
            break;
    }
    FUN_001a0910();
    FUN_001a0ad0();
}
