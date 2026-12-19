/* Network library (gss) functions with no hardware access that game code reaches with no network adapter, portable C checked
   against the original with scripts/mipsdiff (see libgraph.c). */
extern void FUN_001272d8(void *, int, int);   /* memset */

/* (0x225FD8) buffer descriptor init: desc = {buf, size at +8, buf at +4}, then the buffer is cleared. Returns size, or 0 when
   desc, buf or size is null (nothing written). */
int FUN_00225fd8(unsigned int *desc, void *buf, int size)
{
    if (desc == 0 || buf == 0 || size == 0) return 0;
    desc[0] = (unsigned int)buf;
    desc[2] = size;
    desc[1] = (unsigned int)buf;
    FUN_001272d8(buf, 0, size);
    return size;
}
