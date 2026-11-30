#include "symbols.h"

/* file_decompressLzChunk 0x1A44B0, 240 bytes */
/* desc: Decompresses one chunk of an LZ stream, keeping state across calls and returning a negative length if more input is
 * needed. */
int file_decompressLzChunk(unsigned char *src, unsigned char *dst, int len, unsigned char *st)
{
  unsigned char *end = src + len;
  unsigned char n = *st;
  unsigned char *p;
  unsigned char *start = dst;
  if (src < end)
  {
    do
    {
      if (n)
      {
        if (n == 1)
        {
          *dst = *src;
          src++;
          dst++;
          n = 0;
        }
        else
        {
          p = dst - (*src);
          src++;
          while (n--)
          {
            *(dst++) = *(p++);
          }

          n = 0;
        }
      }
      else
      {
        unsigned char b = *src;
        if ((b & 0xC0) == 0xC0)
        {
          n = b & 0x3F;
          src++;
          if (n == 0)
          {
            *st = n;
            return dst - start;
          }
        }
        else
        {
          *dst = b;
          src++;
          dst++;
        }
      }
    }
    while (src < end);
  }
  *st = n;
  return -(dst - start);
}
