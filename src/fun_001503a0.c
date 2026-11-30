#include "symbols.h"

/* FUN_001503a0 0x1503A0, 64 bytes */
void FUN_001503a0(void)
{
    result_initScoreRankings();
    result_initStreakRankings();
    result_commitRecordStub(3);
    result_commitRecordStub(4);
}
