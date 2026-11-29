#include "symbols.h"

/* desc: Calls snd_controlFade(1, 0), which creates a SOUND_FADE task with parameter 0. */
void snd_startFade0(void)
{
    snd_controlFade(1, 0);
}
