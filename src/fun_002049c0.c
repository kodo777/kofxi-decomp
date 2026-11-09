#include "symbols.h"

extern char s_399c80[];
extern void FUN_00204b00(int a0, int a1, int a2, char *a3);

/* FUN_002049c0 0x2049C0, 320 bytes */
void FUN_002049c0(int a0, int a1, char *s, int a3)
{
    char c;
    while ((c = *s) != 0) {
        if (c != ' ') {
            char idx;
            if (c >= '0' && c < ':') {
                idx = c - '0';
            } else {
                switch (c) {
                case '\'': idx = 12; break;
                case '-': idx = 11; break;
                case '.': idx = 13; break;
                case 'r': idx = 14; break;
                default: idx = c - 50; break;
                }
            }
            FUN_00204b00(a0, a1, a3, s_399c80 + idx * 12);
        }
        s++;
        a0 += 16;
    }
}
