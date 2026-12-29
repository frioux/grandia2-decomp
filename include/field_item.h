/*
 * The item file: records of 0x50 bytes, followed by the equipment and use data
 * that they point at. Field names are the labels of the debug menu's item page.
 */
#ifndef FIELD_ITEM_H
#define FIELD_ITEM_H

#include "common.h"

#define ITEM_NONE 0xFFFFFFFF /* no equipment or use data */

typedef struct {
    u8 name[0x12];
    u8 help[0x28]; /* the line about it */
    s8 type;
    s8 rare;
    u8 icon;
    u8 pad3D;
    s8 kind; /* what the battle draws for it: the icon by its name */
    u8 pad3F;
    s32 gold;
    u32 equip; /* offset of its ItemEquipData from the file's start */
    u32 use;   /* offset of its ItemUseData */
    u8 pad4C[4];
} ItemRecord;

typedef struct {
    u8 wearers; /* a bit for each character that can wear it */
    u8 pad1;
    s16 attack;
    s16 defence;
    s16 action;
    s16 move;
    s8 antiKind;
    s8 resistFire;
    s8 resistWind;
    s8 resistEarth;
    s8 resistThunder;
    s8 resistIce;
    s8 status;
    s8 statusRate;
    s8 fire;
    s8 wind;
    s8 earth;
    s8 thunder;
    s8 blizzard;
    s8 water;
    s8 bomb;
    s8 forest;
    u8 effect; /* a skill book: the set of skills it holds */
} ItemEquipData;

typedef struct {
    s8 type;
    s8 target;
    s16 power;
    s16 scope;
    s16 ipSpeed0;
    s16 ipSpeed1;
    s8 effect;
    u8 padB;
    s8 antiKind;
    s8 down;
    s16 ipDamage;
    s16 ipCancel;
    s16 knockBack;
    s8 attackType;
    s8 attackPower;
    s8 status;
    s8 statusRate;
    s8 attack;
    s8 defence;
    s8 action;
    s8 move;
    s8 destroy;
    u8 useEffect;
} ItemUseData;

#endif
