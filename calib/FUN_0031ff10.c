int cam_getScrollYModePriority(int x)
{
    int i;
    int r = 0;
    int tbl[5] = { 0, 2, 1, 4, 3 };
    i = 0; do { if (x == tbl[i]) { r = i; break; } i++; } while (i < 5);
    return r;
}
