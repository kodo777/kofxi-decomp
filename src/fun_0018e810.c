/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define file_findCachedCharaData FUN_0032d2a0_shared_h
#include "symbols.h"
#undef file_findCachedCharaData
#include "charres.h"

extern int g_9bd430[];
extern void file_buildCharaUniPath(void *a, int n);
extern int file_getPackEntry(int, int);
extern int file_findCachedCharaData(int id);
extern void file_createLoadFileToBufferTask(void *buf, int *tbl, int *out);
extern void file_parseCharResSections(int a, int b);

#define ST(r) (*(unsigned char *)&(r)->f94)

/* file_loadCharResStep 0x18E810, 592 bytes */
/* desc: Staged loader for one character's resource file into a free resource slot; returns 1 when loaded. */
int file_loadCharResStep(int a)
{
  char buf[64];
  int off;
  int s;
  CharRes *r;
  unsigned char *slot;
  int *p;
  unsigned short id;
  unsigned short i;
  int v;
  s = (unsigned char) file_findFreeCharResSlot();
  i = a;
  slot = &g_charSlot[i];
  if ((*slot) == 0xFF)
  {
    g_9bbc40[i] = s;
    off = ((unsigned char) s) * 0x98;
    r = (CharRes *) (((char *) g_charRes) + off);
    switch (*((unsigned char *) (&r->f94)))
    {
      case 0:
        if (file_getLoadStatus(0, 0) != (-1))
      {
        return 0;
      }
        id = a;
        p = (int *) (((char *) (&g_charRes[0].f78)) + off);
        *p = 0;
        file_buildCharaUniPath(buf, id);
        if (id == 48)
      {
        *p = file_getPackEntry(5, 12);
        *((unsigned char *) (&r->f94)) = 2;
      }
      else
        if (id == 49)
      {
        *p = file_getPackEntry(5, 13);
        *((unsigned char *) (&r->f94)) = 2;
      }
      else
        if (id == 40)
      {
        *p = file_getPackEntry(5, 11);
        *((unsigned char *) (&r->f94)) = 2;
      }
      else
      {
        v = file_findCachedCharaData(id);
        if (v != 0)
        {
          *p = heap_relocateBlock(v);
          r = (CharRes *) (((char *) g_charRes) + off);
          file_freeCachedCharaData(id);
          *((unsigned char *) (&r->f94)) = 2;
        }
        else
        {
          p = (int *) (((int) (&g_charRes[0].f78)) + off);
          *((int *) (((int) (&g_charRes[0].f78)) + off)) = heap_allocFirstFit64(0x183800);
          file_createLoadFileToBufferTask(buf, g_9bd430, (int *) (((int) (&g_charRes[0].f78)) + off));
          *((unsigned char *) (&r->f94)) = (*((unsigned char *) (&r->f94))) + 1;
        }
      }
        break;

      case 1:
        if (file_getLoadStatus(0, 0) != (-2))
      {
        file_resetLoadStatus();
        *((unsigned char *) (&r->f94)) = (*((unsigned char *) (&r->f94))) + 1;
      }
        break;

      case 2:
        file_parseCharResSections(a, s);
        *slot = s;
        g_charResCount++;
        file_resetLoadStatus();
        return 1;

    }

    return 0;
  }
  return 1;
}
