#include "symbols.h"

/* actor_resolveGuardContact 0x180190, 160 bytes */
/* desc: Resolves a guard contact (type 0x1C standing / 0x1D crouching guard): the attacker's low (0x80) or overhead (0x40) flag at +0x280 turns it into a hit (type 2), otherwise sets guard stun (bit 0x400 at +0x530); then applies the practice gauge mode. */
int actor_resolveGuardContact(char *a, char *b)
{
    unsigned char k = (unsigned char)(*(unsigned char *)(b + 12) - 28);
    char *p = *(char **)(a + 0x518);

    switch (k) {
    case 0:
        if (*(unsigned char *)(p + 0x280) & 0x80) {
            b[12] = 2;
        } else {
            *(unsigned int *)(a + 0x530) |= 0x400;
        }
        break;
    case 1:
        if (*(unsigned char *)(p + 0x280) & 0x40) {
            b[12] = 2;
        } else {
            *(unsigned int *)(a + 0x530) |= 0x400;
        }
        break;
    case 2:
        *(unsigned int *)(a + 0x530) |= 0x800;
        break;
    }
    practice_applyActivationGaugeMode();
    return -1;
}
