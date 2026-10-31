/* NON-MATCHING best attempt: best 99.8%: only addu operand order differs (addu v1,v1,a1 vs ours addu v1,a1,v1) in the add arm; tried h2+step, step+h2, += , local temp, -= in else arm */
#include "symbols.h"

typedef struct S3300b0 {
    char pad0;
    signed char b1;
    short h2;
    char pad4[8];
    int dir;
    char pad10[4];
    short step;
    char pad16[2];
    int limit;
    char pad1c[16];
    int flag;
} S3300b0;

/* FUN_003300b0 0x3300B0, 208 bytes */
void FUN_003300b0(S3300b0 *p)
{
    if (p->dir == 0) {
        p->h2 = p->step + p->h2;
        if (p->h2 >= p->limit) {
            p->h2 = p->limit;
            p->b1++;
            if (p->flag != 0) {
                g_1dde810 |= 2;
            }
        }
    } else {
        p->h2 -= p->step;
        if (p->h2 <= p->limit) {
            p->h2 = p->limit;
            p->b1++;
            if (p->flag != 0) {
                g_1dde810 |= 2;
            }
        }
    }
}
