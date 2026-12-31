#include "symbols.h"

/* fun_003417f0 0x3417F0, 112 bytes */
/* desc: Loads a gallery picture, reads its header words and sets up the viewer for it. */
void scene_GalleryViewerOpenPicture(int a)
{
  int *p;
  int *new_var;
  scene_GalleryViewerLoadPicture(a);
  new_var = (0, g_1ddea58);
  g_1ddea90 = a;
  if (((!p) && (!p)) && (!p))
  {
  }
  p = new_var;
  g_1ddeaa0 = p[0];
  g_1ddeaa4 = p[1];
  g_1ddeaa8 = p[2];
  g_1ddeaac = p[3];
  scene_GalleryViewerFitPicture();
}
