#include "symbols.h"
extern void gfx_queueUiQuadRotated(int, int, int, int, int, int, int, int, int, int, int, int, int);

/* scene_ChallengeSelectDetailTask 0x352F40, 432 bytes */
/* desc: task that zooms in the selected challenge's detail panel while it is being confirmed */
void scene_ChallengeSelectDetailTask(Task *task)
{
  float t;
  int w;
  int h;
  int y;
  int y2;
  int x;
  if (!((g_1dde818 > 2) && (g_1dde818 <= (5 - 1))))
  {
    task_destroy(task);
    return;
  }
  if (g_1dfbf28 >= 0.05f)
  {
    g_1dfbf28 = g_1dfbf28 - 0.05f;
  }
  else
  {
    g_1dde810 = 2;
    g_1dfbf28 = 0.0f;
  }
  t = 1.0f - g_1dfbf28;
  h = 192.0f * t;
  w = 512.0f * t;
  y = 240 - (w / 2);
  y2 = y - 16;
  x = 320 - (h / 2);
  gfx_queueUiQuadRotated(x, y2, -22477, h, w, 32, 0, 192, 512, 208, 0, 2, 90);
  gfx_queueUiQuadRotated(x, y2, -22477, h, w, 32, 0, 192, 512, 255, 0, 3, 90);
}
