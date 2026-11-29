#include "symbols.h"

typedef struct { unsigned int w[17]; } Ent17;

/* gfx_sortUiQuadsByDepth 0x303170, 240 bytes */
/* desc: Bubble-sorts the queued UI quad entries by their depth word. */
void gfx_sortUiQuadsByDepth(Ent17 *arr, int n)
{
    int i, j;
    Ent17 tmp;
    int last = n - 1;

    for (i = 0; i < last; i++) {
        for (j = last; i < j; j--) {
            if (arr[j - 1].w[14] > arr[j].w[14]) {
                tmp = arr[j];
                arr[j] = arr[j - 1];
                arr[j - 1] = tmp;
            }
        }
    }
}
