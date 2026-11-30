#include "symbols.h"

/* bullet_cmdEndStep 0x144C30, 64 bytes */
/* desc: Script command that ends this frame's script run, moving on to the following commands if a step advance was requested and
 * otherwise clearing the first-frame flag. */
int bullet_cmdEndStep(int a, char *b)
{
    *(int *)(b + 0x3FC) = a;
    if (*(unsigned char *)(b + 0x438) & 4) {
        bullet_requestStepAdvance((Actor *)(b));
    } else {
        *(unsigned char *)(b + 0x438) &= 0xFD;
    }
    return 0x10;
}
