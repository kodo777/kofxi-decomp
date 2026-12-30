/* Ranking tables (records screen, name entry, results): 10 rows per table.
   g_92ed50, g_92edf0, g_92ee90: score rankings (RankRow); g_92ec50, g_92ecd0: rankings with a 2-byte value (RankRowShort):
   a win count on the name entry screen (0x17C4C0), drawn as digits by 0x3250E0. Default contents: g_35e4c0, g_35e560, g_35e5e0. */
#ifndef RECORDS_H
#define RECORDS_H
typedef struct RankRow {          /* 16 bytes */
    short chara[3];               /* 0x0: the team's three character ids */
    char initials[4];             /* 0x6: three letters and a NUL (scene_RecordsDrawInitials) */
    char pad[2];                  /* 0xA */
    unsigned int score;           /* 0xC: compared unsigned (menu_findScoreRank) */
} RankRow;
typedef struct RankRowShort {     /* 12 bytes */
    short chara[3];               /* 0x0 */
    char initials[4];             /* 0x6 */
    unsigned short value;         /* 0xA: win count or time, by table */
} RankRowShort;
#endif
