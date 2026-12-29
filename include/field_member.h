/*
 * A party member's saved record. The field names are the labels of the debug
 * menu's member status page.
 */
#ifndef FIELD_MEMBER_H
#define FIELD_MEMBER_H

#include "common.h"

#define MEMBER_EQUIP_COUNT 6
#define MEMBER_SKILL_SLOTS 6

typedef struct {
    u8 pad0[0x12];
    s8 level;
    u8 pad13;
    s32 exp;
    s32 nextExp;
    s16 maxHp;
    s16 hp;
    s16 maxMp;
    s16 mp;
    s16 maxSp;
    s16 sp;
    s16 str;
    s16 sta;
    s16 agi;
    s16 run;
    s16 mgp;
    s16 mrg;
    s16 ofe;
    s16 def;
    s16 act;
    s16 mov;
    s16 mofs;
    s16 mdef;
    s16 equip[MEMBER_EQUIP_COUNT]; /* weapon, clothes, cap, boots, accessory, egg */
    s8 skillMax;
    s8 skillItem[MEMBER_SKILL_SLOTS];
    s8 skillNo[MEMBER_SKILL_SLOTS];
    s8 resistFire;
    s8 resistWind;
    s8 resistEarth;
    s8 resistThunder;
    s8 resistIce;
    u8 resistStatus; /* a bit for each */
    s8 fire;
    s8 wind;
    s8 earth;
    s8 thunder;
    s8 blizzard;
    s8 water;
    s8 bomb;
    s8 forest;
    u8 status; /* a bit for each */
    s8 ai;     /* the battle tactic */
    u8 pad69[3];
} SaveMember; /* 0x6C */

extern SaveMember *gMembers;

#endif
