#include "symbols.h"

extern char s_9e94d0[];
extern char s_9e9530[];
extern char s_9e94b0[];
void FUN_0020cc40(void);
void FUN_0020cb50(int, int, char *);

/* FUN_0020cd00 0x20CD00, 224 bytes */
void FUN_0020cd00(void)
{
    FUN_0020cc40();
    if (g_9e9490 == 0) {
        FUN_0020cb50(0x50, 0x14, s_9e9510);
        FUN_0020cb50(0xE0, 0x14, s_9e94d0);
        FUN_0020cb50(0x176, 0x14, s_9e9530);
        FUN_0020cb50(0x206, 0x14, s_9e94b0);
    } else {
        FUN_0020cb50(0x176, 0x14, s_9e9510);
        FUN_0020cb50(0x206, 0x14, s_9e94d0);
        FUN_0020cb50(0x50, 0x14, s_9e9530);
        FUN_0020cb50(0xE0, 0x14, s_9e94b0);
    }
}
