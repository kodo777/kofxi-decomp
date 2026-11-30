#include "symbols.h"

/* fun_0013e6f0 0x13E6F0, 96 bytes */
/* desc: Reads the per-character-matchup byte from table 6 that is added into the AI level. */
unsigned char com_getMatchupLevelBonus(char *a, char *b)
{
    unsigned char *base = (unsigned char *)com_getCommonParamTable(6);
    if (base == 0) {
        return 0;
    }
    {
        int x = *(unsigned short *)(a + 0xEA);
        int y = *(unsigned short *)(b + 0xEA);
        return (base + x * 0x30)[y];
    }
}
