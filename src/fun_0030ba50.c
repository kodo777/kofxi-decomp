#include "symbols.h"

/* sceVu0CopyVector 0x30BA50, 16 bytes: libvu0 sceVu0CopyVector (inline asm, $6 temp) */
void sceVu0CopyVector(float *v0, float *v1)
{
    __asm__ __volatile__("lq    $6,0x0(%1)\n sq    $6,0x0(%0)\n" : : "r"(v0), "r"(v1) : "$6");
}
