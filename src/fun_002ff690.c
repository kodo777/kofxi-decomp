#include "symbols.h"
extern void FUN_002fd030(void);
extern void FUN_002fda10(void);

extern unsigned char g_9cb288;
extern unsigned char g_1cb0c28;
extern void FUN_002099d0(void (*fn)(void));
extern void FUN_002ff700(void);

/* FUN_002ff690 0x2FF690, 112 bytes */
void FUN_002ff690(void)
{
    if (g_9cb288 == 0) {
        FUN_002099d0(FUN_002fda10);
    } else {
        FUN_001a4610(2);
        g_9e9728 = 1;
        g_1cb0c28 = 0;
        FUN_002fd030();
        FUN_002fdfa0(FUN_002ff700);
    }
}
