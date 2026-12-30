#include "symbols.h"

extern int g_9ba7e0[];
extern int file_openPackHandle(int name);
extern int file_bytesToSectorsStub(int);
extern void file_readSectorsStub(int, int, void *);
extern void file_seekStub(int, int, int);

/* result_loadPackDirectory 0x177750, 624 bytes */
static inline int FUN_00177750_inline(char *name)
{
  return file_openPackHandle((int)name);
}

/* desc: Reads a file's entry count and 12-byte records from disc and copies two words per entry into a table. */
int result_loadPackDirectory(char *name, int id)
{
  int n;
  int cnt;
  int i;
  int n2;
  int sz1;
  int sz2;
  register int h;
  unsigned short *p;
  int *q;
  int *a;
  int *b;
  h = FUN_00177750_inline(name);
  n = file_bytesToSectorsStub(2);
  sz1 = n << 11;
  p = (unsigned short *) heap_arenaAlloc(&g_9bad78, sz1);
  if (p != 0)
  {
    cnt = 0;
    mem_setBlocks32(p, cnt, sz1 >> 5);
    file_readSectorsStub(h, n, p);
    cnt = *p;
    heap_arenaFree(&g_9bad78, (unsigned)p);
    n2 = file_bytesToSectorsStub((cnt * 12) + 4);
    sz2 = n2 << 11;
    q = (int *) heap_arenaAlloc(&g_9bad78, sz2);
    if (q != 0)
    {
      mem_setBlocks32(q, 0, sz2 >> 5);
      file_seekStub(h, 0, 1);
      file_readSectorsStub(h, n2, q);
      a = q + 2;
      b = q + 3;
      for (i = n2 * 0; i < cnt; i++)
      {
        g_9ba7e0[(i * 2) + 1] = a[i * 3];
        g_9ba7e0[i * 2] = b[i * 3];
      }

      heap_arenaFree(&g_9bad78, (unsigned)q);
      return h;
    }
    return 0;
  }
  return 0;
}
