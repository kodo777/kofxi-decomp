/* Game mode byte at 0x9E9780 (g_gameMode, u8). Observed in PCSX2, see analysis/notes/scene-observations.md. */
#ifndef GAMEMODE_H
#define GAMEMODE_H
enum GameMode {
    GM_ARCADE = 0,          /* confirmed; also the value at the main menu */
    GM_ARCADE_VS = 1,       /* confirmed */
    GM_SINGLE_PLAY = 2,     /* confirmed */
    GM_SINGLE_PLAY_VS = 3,  /* confirmed */
    GM_TEAM_PLAY = 4,       /* confirmed */
    GM_TEAM_PLAY_VS = 5,    /* confirmed */
    GM_ENDLESS = 6,         /* confirmed */
    GM_CHALLENGE = 7,       /* confirmed, all challenges */
    GM_PRACTICE = 8,        /* confirmed */
    GM_UNKNOWN_10 = 10,     /* unknown: code has a special path for 10 */
    GM_NETWORK_13 = 13,     /* guess: code tests mode - 13 < 2 */
    GM_NETWORK_14 = 14      /* guess */
};
#endif
