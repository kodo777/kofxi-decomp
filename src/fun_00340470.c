#include "symbols.h"
#include "divcheck.h"

/* scene_GalleryPulseValue 0x340470, 96 bytes */
/* desc: Maps a phase counter to a value that rises to a peak and then falls, used for the gallery cursor's pulsing alpha. */
unsigned char scene_GalleryPulseValue(unsigned char a, unsigned char b, unsigned char c)
{
    if (b > a) {
        b = c - (c * (b - (a + 1))) / (a + 1);
    } else {
        b = (b * c) / a;
    }
    return b;
}
