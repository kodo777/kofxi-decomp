#include "symbols.h"
#include "scene.h"

typedef struct F1854f0Inner {
    short x0, x2;
    char pad04[0x48 - 4];
    int i48, i4c;
    char pad50[0x8c - 0x50];
    unsigned char b8c;
    char pad8d[0xdc - 0x8d];
    int dc;
    char pade0[0xf2 - 0xe0];
    unsigned short hf2;
    char padf4[0x35d - 0xf4];
    unsigned char b35d;
    char pad35e;
    unsigned char b35f;
    char pad360[0x36d - 0x360];
    unsigned char b36d;
    char pad36e;
    unsigned char b36f;
    char pad370[0x3a4 - 0x370];
    unsigned short h3a4;
} F1854f0Inner;
typedef struct F1854f0Obj { char pad[0x10]; F1854f0Inner *inner; } F1854f0Obj;
typedef struct F1854f0Arg {
    unsigned char side;
    char pad01[0x0a - 1];
    unsigned char b0a[9];
    unsigned char b13;
    short h14;
    unsigned char b16;
    char pad17;
    short h18, h1a;
    unsigned short h1c;
} F1854f0Arg;
typedef struct F1854f0Ret { char pad[0x10]; short *p; } F1854f0Ret;

extern F1854f0Ret *side_getOpponentPointTask(int);
extern unsigned short tbl_363e90[];

/* FUN_001854f0 0x1854F0, 560 bytes */
#pragma push
#pragma opt_rebuildconditionals off
/* permclean: removed the new_var alias, the pointer q (both writes are now arg->b0a[idx]) and the reuse of idx for arg->b16 in the
   last if; kept: the byte-offset accesses to g_sides (as g_sides[side].member the four member addresses are built differently)
   and the long form of the 0x80 clear (as a compound assignment it becomes one andi) */
void FUN_001854f0(F1854f0Arg *arg, short v)
{
  unsigned char hi = (v & 0xf0) >> 4;
  /* byte offset of g_sides[arg->side]: each member's address is formed on its own, then the offset is added */
  int sideOff = arg->side * 0x248;
  F1854f0Obj **members = (F1854f0Obj **) (((char *) (&g_sides[0].memberPtr[0])) + sideOff);
  unsigned char idx = *((unsigned char *) ((v & 0xf) + ((int) (((char *) (&g_sides[0].b28)) + sideOff))));
  F1854f0Inner *cur = members[*(((unsigned char *) (&g_sides[0].b03)) + sideOff)]->inner;
  F1854f0Obj *obj = members[idx];
  F1854f0Inner *inner = obj->inner;
  if ((((int *) (((char *) (&g_sides[0].w64[2])) + sideOff))[idx] != 0) && (obj != 0))
  {
    arg->b0a[idx] = 7;
    inner->hf2 = tbl_363e90[hi];
    inner->h3a4 |= 0x20;
    inner->h3a4 &= ~0x20;
    inner->h3a4 = inner->h3a4 & (~0x80);  /* not &=: keeps the mask in a register (and, not andi) */
    inner->b35d = 0;
    inner->b35f = 0;
    inner->b36d = 0;
    inner->b36f = 0;
    {
      short *point = side_getOpponentPointTask(inner->dc)->p;
      int dx;
      arg->b13 = cur->b8c;
      arg->h14 = *point;
      dx = -0x4e0;
      if (arg->b13 & 2)
      {
        dx = 0x4e0;
      }
      inner->x0 = arg->h14 + ((short) dx);
    }
    inner->x2 = 0x2a0;
    inner->i48 = 0;
    inner->i4c = 0;
    arg->b13 ^= 2;
    inner->b8c = arg->b13;
    if (arg->b16 & 2)
    {
      arg->b0a[idx] = 6;
      inner->hf2 = arg->h1c;
      if (!(cur->b8c & 2))
      {
        arg->h18 = -arg->h18;
      }
      if (!(cur->b8c & 1))
      {
        arg->h1a = -arg->h1a;
      }
      inner->x0 = cur->x0 + arg->h18;
      inner->x2 = cur->x2 + arg->h1a;
      inner->i48 = 0;
      inner->i4c = 0;
    }
  }
}
#pragma pop
