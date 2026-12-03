#include "symbols.h"
extern void FUN_00309d70(float *out, void *m, int a, int n);

/* stage_isBoxCulled 0x309A20, 640 bytes */
/* desc: Transforms eight box corners and returns 1 if all lie beyond one screen edge. */
int stage_isBoxCulled(int a)
{
    float v[8][4];
    FUN_00309d70(&v[0][0], g_1d31f00, a, 8);
    if (v[0][0] < 1728.0f && v[1][0] < 1728.0f && v[2][0] < 1728.0f && v[3][0] < 1728.0f &&
        v[4][0] < 1728.0f && v[5][0] < 1728.0f && v[6][0] < 1728.0f && v[7][0] < 1728.0f)
        return 1;
    if (!(v[0][0] <= 2368.0f) && !(v[1][0] <= 2368.0f) && !(v[2][0] <= 2368.0f) && !(v[3][0] <= 2368.0f) &&
        !(v[4][0] <= 2368.0f) && !(v[5][0] <= 2368.0f) && !(v[6][0] <= 2368.0f) && !(v[7][0] <= 2368.0f))
        return 1;
    if (!(v[0][1] <= 2272.0f) && !(v[1][1] <= 2272.0f) && !(v[2][1] <= 2272.0f) && !(v[3][1] <= 2272.0f) &&
        !(v[4][1] <= 2272.0f) && !(v[5][1] <= 2272.0f) && !(v[6][1] <= 2272.0f) && !(v[7][1] <= 2272.0f))
        return 1;
    if (v[0][1] < 1824.0f && v[1][1] < 1824.0f && v[2][1] < 1824.0f && v[3][1] < 1824.0f &&
        v[4][1] < 1824.0f && v[5][1] < 1824.0f && v[6][1] < 1824.0f && v[7][1] < 1824.0f)
        return 1;
    return 0;
}
