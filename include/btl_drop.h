/* What beaten enemies drop (src/battle/item_drop.c). */
#ifndef BTL_DROP_H
#define BTL_DROP_H

#include "ninja.h"

#define DROPS 8             /* that lie about at once, and purses that are counted */

/* UnitSheet.drop, below FIND_BETTER: an item from 4 on */
#define DROP_COIN 0
#define DROP_PURSE 1
#define DROP_RICH_PURSE 2
#define DROP_NOTHING 3

/* times how good a find it is */
#define FIND_BETTER 0x10000

extern s32 btlDropPurses[DROPS]; /* kinds + 1, for the result screen */
extern s32 btlDropPurseCount;

extern void BtlDropItemModelsLoad(void);
extern void BtlDropModelsLoad(void *pack);
extern void BtlSpoilsRoll(void);
extern void BtlDropModelsRelease(void);
extern void BtlEnemyDrop(s32 type, NJS_VECTOR *p);
extern void BtlDropObjsUpdate(void);
extern void BtlDropObjsDraw(void);

#endif
