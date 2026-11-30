#include "symbols.h"

typedef struct {
    int f0;
    unsigned char f4[7];
    unsigned char fB[6];
    short f12;
    short f14;
    short pad16;
    int f18;
    short f1C;
    short pad1E;
    int f20;
    short f24;
    short pad26;
} E9be8c0;

extern E9be8c0 g_9be8c0[2][4];

/* desc: Initialises the per-port, per-slot vibration work entries. */
void pad_initVibration(void) {
    unsigned char i;
    unsigned char j;
    E9be8c0 *p;

    i = 0;
    do {
        j = 0;
        do {
            p = &g_9be8c0[i][j];
            j++;
            p->f4[0] = i;
            p->f0 = 0;
            p->f4[1] = 0xFF;
            p->fB[0] = 0;
            p->f4[2] = 0xFF;
            p->fB[1] = 0;
            p->f4[3] = 0xFF;
            p->fB[2] = 0;
            p->f4[4] = 0xFF;
            p->fB[3] = 0;
            p->f4[5] = 0xFF;
            p->fB[4] = 0;
            p->f4[6] = 0xFF;
            p->fB[5] = 0;
            p->f12 = 0;
            p->f14 = 0;
            p->f18 = 0;
            p->f1C = 0;
            p->f20 = 0;
            p->f24 = 0;
            p->f4[1] = 0;
            p->f4[2] = 1;
        } while (j < 4);
        i++;
    } while (i < 2);
}
