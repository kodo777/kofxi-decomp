#include "symbols.h"

/* com_checkCondOpDone 0x141910, 144 bytes */
typedef struct S141910 {
    char pad0[0x208]; int f208; char pad1[0x214 - 0x20c]; int f214;
    char pad2[0x220 - 0x218]; int f220; char pad3[0x234 - 0x224]; unsigned short f234;
} S141910;

/* desc: Script op completion handler that evaluates the condition through the g_comOpCond handler for the op group and ends the
 * script if the result requires it. */
int com_checkCondOpDone(int a, void *b, S141910 *c)
{
    if (c->f220 == 0) {
        g_comOpCond[a](b, c);
        c->f214 = 1;
    }
    if (c->f234 != 0) {
        c->f208 = 0;
    }
    return 2;
}

int com_checkEndOpDone(int a, int b)
{
    return b != 0 ? 0 : 2;
}
