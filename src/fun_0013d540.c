#include "symbols.h"

extern int side_getPointActor(int);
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
  matchupBonus = com_getMatchupLevelBonus(obj, (char *)enemy);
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
