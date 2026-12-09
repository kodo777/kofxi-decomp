#include "symbols.h"
extern int com_isScriptOpInGroup(int a, int i);

extern int com_getScriptOpIndex(int a, int i);

/* com_getNextOpTriggerType 0x13F9B0, 176 bytes */
/* desc: Returns a code for the following script byte when it belongs to opcode group 8, else 0. */
int com_getNextOpTriggerType(char *a)
{
    unsigned char *p = *(unsigned char **)(a + 520) + 1;

    if (!com_isScriptOpInGroup(p[0], 8)) {
        return 0;
    }
    switch ((unsigned char)com_getScriptOpIndex(p[0], 8)) {
    case 0: return 6;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    }
    return 0;
}
