#include "symbols.h"

/* result_initRankings 0x1503A0, 64 bytes */
/* desc: Initialises the score and streak ranking tables and passes both to the record commit stub. */
void result_initRankings(void)
{
    result_initScoreRankings();
    result_initStreakRankings();
    result_commitRecordStub(3);
    result_commitRecordStub(4);
}
