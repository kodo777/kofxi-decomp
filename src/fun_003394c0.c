#include "symbols.h"

extern int FUN_0012a0f8(char *);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);

static inline int conv(int c)
{
    if (c == ' ') {
        return -1;
    } else if (c == '?') {
        return 45;
    } else if (c == '!') {
        return 44;
    } else if (c == ',') {
        return 10;
    } else if (c == '.') {
        return 11;
    } else if (c == '+') {
        return 12;
    } else if (c == '-') {
        return 13;
    } else if (c >= 'A' && c < 'O') {
        return c - 49;
    } else if (c >= 'O' && c < '[') {
        return c - 47;
    } else if (c >= '0' && c < ':') {
        c -= 48;
    }
    return c;
}

static inline int drawChar(int x, int y, int c)
{
    if (c != -1) {
        gfx_queueUiQuad(x, y,-22477, 16, 32, (c % 16) * 16, (c / 16) * 32 + 416, 16, 32, 255, 0, 1);
        return x + 16;
    }
    return x + 16;
}

#pragma push
#pragma opt_propagation off
/* practice_drawCenteredText 0x3394C0, 560 bytes */
/* desc: Draws a string centred on x with the 16x32 font of the practice settings page. */
void practice_drawCenteredText(int x, int y, char *s)
{
  int n;
  int c;
  n = FUN_0012a0f8(s);
 do { } while (0);
  x -= (n / 2) * 16;
  if (n % 2)
  {
    x -= 8;
  }
  if (*s)
  {
    y -= 16;
    do
    {
      c = (c = conv(*s));
      x = drawChar(x, (0, y), c);
      s++;
    }
    while (*s);
  }
}
#pragma pop
