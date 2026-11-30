#include "symbols.h"

/* actor_catchCondPosture1 0x194190, 96 bytes */
/* desc: Catch condition that requires the byte at 0x354 to be 1 and then applies the common 0/1 test. */
int actor_catchCondPosture1(int a0, char *a1)
{
    if (*(unsigned char *)(a1 + 0x354) == 1) {
        return actor_catchCondPosture01(a0, a1);
    }
    return 0;
}

/* desc: Catch condition that passes when the byte at 0x354 is 2. */
int actor_catchCondPosture2(int a0, char *a1)
{
    return *(unsigned char *)(a1 + 0x354) == 2;
}

/* desc: Catch condition that always passes. */
int actor_catchCondAlways(void)
{
    return 1;
}

/* desc: Catch condition that passes when either of flags 0x18 at 0x494 is set. */
int actor_catchCondFlags18(int a0, char *a1)
{
    return (*(int *)(a1 + 0x494) & 0x18) != 0;
}
