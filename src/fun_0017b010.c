#include "symbols.h"

/* FUN_0017b010 0x17B010, 48 bytes */
char *FUN_0017b010(char *a, unsigned char *b)
{
    snd_controlFade(1, b[190]);
    return a + 2;
}
