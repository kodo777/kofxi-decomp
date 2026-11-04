#include "symbols.h"

extern void FUN_0018b4f0(int);
extern void FUN_0018b5a0(int);

/* FUN_0014a930 0x14A930, 128 bytes */
void FUN_0014a930(void)
{
    unsigned int i;

    i = 0;
    if (g_9b6dc0 != 0) {
        do {
            int e = g_9b6bc0[i];
            if (*(unsigned char *)(e + 0x438) & 0x40) {
                FUN_0018b4f0(e);
                FUN_0018b5a0(e);
            }
            i++;
        } while (i < (unsigned int)g_9b6dc0);
    }
}
