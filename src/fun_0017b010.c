#include "symbols.h"

/* result_cmdFadeSound 0x17B010, 48 bytes */
/* desc: Script command that calls snd_controlFade with a byte parameter taken from the object. */
char *result_cmdFadeSound(char *a, unsigned char *b)
{
    snd_controlFade(1, b[190]);
    return a + 2;
}
