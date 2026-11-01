#include "symbols.h"

extern void FUN_00151cb0(void *obj, void *p, unsigned char c, float x, float y, int flag);

/* FUN_00152790 0x152790, 32 bytes */
void FUN_00152790(char *obj)
{
    FUN_00151cb0(obj, obj + 0x8c, *(unsigned char *)(obj + 0x79), *(float *)(obj + 0x7c), *(float *)(obj + 0x80), 1);
}
