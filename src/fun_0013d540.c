/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define com_getHealthRank FUN_0013d780_shared_h
#define com_getHealthCompareRank FUN_0013d7e0_shared_h
#define com_getTimeRank FUN_0013d860_shared_h
#define com_getDifficulty FUN_0013e170_shared_h
#define com_getSkillStep FUN_0013e1a0_shared_h
#define com_getLostMemberCount FUN_0013e6c0_shared_h
#define com_getMatchupLevelBonus FUN_0013e6f0_shared_h
#define com_getCommonParamTable FUN_0018dd20_shared_h
#include "symbols.h"
#undef com_getHealthRank
#undef com_getHealthCompareRank
#undef com_getTimeRank
#undef com_getDifficulty
#undef com_getSkillStep
#undef com_getLostMemberCount
#undef com_getMatchupLevelBonus
#undef com_getCommonParamTable

extern int side_getPointActor(int);
extern int com_getDifficulty(void);
extern int com_getSkillStep(void);
extern int com_getHealthRank(char *);
extern int com_getHealthCompareRank(char *);
extern int com_getTimeRank(void);
extern unsigned char com_getLostMemberCount(int);
extern unsigned char com_getMatchupLevelBonus(char *, int);
extern int com_getCommonParamTable(int idx);
extern unsigned char g_415c78;
extern unsigned char g_415c80;
extern unsigned char g_415c88;
extern unsigned char g_415c90;
extern unsigned char g_415c98;
extern unsigned char g_415ca0;

/* permclean: removed the new_var alias, the unused q, the redundant parentheses and the one-letter names; kept: enemySide declared after enemy (declared first, enemy and enemySide swap s1/s5, 99.7%) */
int com_calcAiLevel(char *obj)
{
  int side;
  int compareRank;
  int difficulty;
  int skillStep;
  int timeRank;
  int healthRank;
  int matchupBonus;
  int table;
  int lost;
  int enemyLost;
  int enemy;
  int enemySide;
  unsigned char base;
  unsigned char *p;
  int level;

  enemy = side_getPointActor(*(int *)(obj + 0xdc));
  if (enemy == 0)
  {
    return 0;
  }
  enemySide = (*(unsigned int *)(enemy + 0xdc) & 0xc) >> 2;
  side = (*(unsigned int *)(obj + 0xdc) & 0xc) >> 2;
  difficulty = com_getDifficulty();
  skillStep = com_getSkillStep();
  healthRank = com_getHealthRank(obj);
  compareRank = com_getHealthCompareRank(obj);
  timeRank = com_getTimeRank();
  lost = com_getLostMemberCount(side);
  enemyLost = com_getLostMemberCount(enemySide);
  matchupBonus = com_getMatchupLevelBonus(obj, enemy);
  level = 0;

  table = com_getCommonParamTable(0);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + (difficulty + skillStep * 8));
  g_415c78 = *p;
  level += *p;

  table = com_getCommonParamTable(1);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + difficulty);
  g_415c80 = *p;
  level += *p;

  table = com_getCommonParamTable(2);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + timeRank);
  base = *p;
  g_415c88 = base;
  level += *p;
  g_415c88 = base + ((signed char *)p)[compareRank * 5];
  level += p[compareRank * 5];

  table = com_getCommonParamTable(3);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + healthRank);
  base = *p;
  g_415c90 = base;
  level += *p;
  g_415c90 = base + ((signed char *)p)[compareRank * 4];
  level += p[compareRank * 4];

  table = com_getCommonParamTable(4);
  if (table == 0)
  {
    return 0;
  }
  p = (unsigned char *)(table + (lost + enemyLost * 3));
  g_415c98 = *p;
  level += *p;

  level += matchupBonus;
  g_415ca0 = matchupBonus;
  if (level >= 16)
  {
    level = 15;
  }
  return level;
}
