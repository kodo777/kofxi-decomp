#include "symbols.h"

extern void FUN_00141c70(char *p);

/* FUN_0014a6e0 0x14A6E0, 528 bytes */
void FUN_0014a6e0(char *p)
{
    if (*(unsigned int *)(p + 0x410) & 0x200000) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x410) & 0x400000) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x410) & 0x800000) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x410) & 0x1000000) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x410) & 0x20000) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x410) & 0x40000) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x410) & 0x80000) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x410) & 0x100000) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x410) & 0x2000000) FUN_00141c70(p);
    if (*(unsigned short *)(p + 0x46C) & 0x100) FUN_00141c70(p);
    if (*(unsigned short *)(p + 0x46C) & 0x200) FUN_00141c70(p);
    if (*(unsigned short *)(p + 0x46C) & 0x400) FUN_00141c70(p);
    if (*(unsigned short *)(p + 0x46C) & 0x800) FUN_00141c70(p);
    if (*(unsigned short *)(p + 0x46C) & 0x1000) FUN_00141c70(p);
    if (*(unsigned short *)(p + 0x46C) & 0x2000) FUN_00141c70(p);
    if (*(unsigned short *)(p + 0x46C) & 0x4000) FUN_00141c70(p);
    if (*(unsigned short *)(p + 0x46C) & 0x8000) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x474) & 1) FUN_00141c70(p);
    if (*(unsigned int *)(p + 0x474) & 2) FUN_00141c70(p);
}
