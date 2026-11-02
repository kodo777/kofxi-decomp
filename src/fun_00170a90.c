#include "symbols.h"

/* FUN_00170a90 0x170A90, 80 bytes */
extern char g_9b4868;
void FUN_001a0cc0(void);
void FUN_00170ae0(int);

void FUN_00170a90(int a)
{
    if (g_9b4868 != 0) {
        FUN_001a0cc0();
        scene_change(FUN_00170ae0, a);
    }
}
