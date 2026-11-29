#include "symbols.h"

/* scene_requestId06 0x175E70, 64 bytes */
/* desc: sets current scene to scene_Id06 unless the scene id is already 6 */
void scene_requestId06(void)
{
    if (g_sceneId != 6) {
        scene_setCurrent((int)scene_Id06);
    }
}
