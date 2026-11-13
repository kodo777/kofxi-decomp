#include "symbols.h"

extern void FUN_0010f948(void *, ...);
extern int FUN_00115c50(void *);
extern int FUN_001159b8(int, int, int, void *);
extern int FUN_00115bc0(int);
extern int FUN_00115fe8(void *, int, void *);
extern int FUN_001a7f60(void);
extern void FUN_001a3d10(void);
extern char D_3DF520[], D_3DF540[], D_3DF560[], D_3DF580[], D_3DF5A0[], D_3DF5B0[], D_3DF5D0[];
extern char D_3DF480[], D_3DF4E0[];
typedef struct { char n[0x54]; } R54;
extern R54 D_3669E0[];
extern char D_366BE0[];

/* FUN_001a39a0 0x1A39A0, 672 bytes */
void FUN_001a39a0(void)
{
    int sp[1];
    int i;
    int h;
    int off;
    char *p;
    char *q;

    FUN_0010f948(D_3DF520);
    i = 0;
    if (D_366BE0[0] != 0) {
        do {
            off = i * 0x54;
            h = FUN_00115c50(D_3669E0[i].n);
            if (h < 0) {
                FUN_0010f948(D_3DF540, (char *)D_3669E0 + off);
                i++;
            } else if (FUN_001159b8(h, 0, 0, &sp[0]) < 0 && h < 0) {
                FUN_0010f948(D_3DF560, (char *)D_3669E0 + off);
                i++;
            } else if (FUN_00115bc0(h) < 0 && h < 0) {
                FUN_0010f948(D_3DF580, (char *)D_3669E0 + off);
                i++;
            } else {
                FUN_0010f948(D_3DF5A0, (char *)D_3669E0 + off);
                i++;
            }
        } while (D_366BE0[i * 0x54] != 0);
    }
    FUN_0010f948(D_3DF5B0);
    if (D_366BE0[0] != 0) {
        p = D_366BE0;
        q = D_366BE0;
        do {
            h = *(int *)(p + 0x50);
            if (h == 1) {
                if (FUN_00115fe8(q, 0, 0) > 0) {
                    FUN_001a3d10();
                }
            } else if (h == 2) {
                while (FUN_00115fe8(q, 0x5a, D_3DF480) < 0) {}
            } else if (h == 3) {
                while (FUN_00115fe8(q, 0x16, D_3DF4E0) < 0) {}
            } else {
                while (FUN_00115fe8(q, 0, 0) < 0) {}
            }
            p += 0x54;
            q += 0x54;
        } while (*p != 0);
    }
    while (FUN_001a7f60() < 0) {}
    FUN_0010f948(D_3DF5D0);
}
