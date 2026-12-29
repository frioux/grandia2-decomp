/* What the program that starts a battle hands over, and gets back. */
#ifndef BTL_HANDOFF_H
#define BTL_HANDOFF_H

#include "common.h"

typedef struct {
    s32 id;
    u8 unk4[8];
} HandoffMember;

/* a kind of enemy in the encounter and how many of it are left */
typedef struct {
    s32 id;
    s32 count;
    u8 unk8[0x18];
} HandoffEnemy;

/* a party member as the save data keeps them */
typedef struct {
    u8 unk0[0x12];
    s8 level;               /* +0x12 */
    u8 unk13;
    s32 experience;         /* +0x14 */
    s32 toNext;
    s16 maxHp;              /* +0x1C */
    s16 hp;
    s16 stat20;
    s16 stat22;
    s16 stat24;
    s16 stat26;
    s16 stat28;
    s16 stat2A;
    s16 stat2C;
    s16 stat2E;
    s16 stat30;
    s16 stat32;
    u8 unk34[0xC];
    s16 stat40[6];          /* what is carried and equipped */
    s8 unk4C;               /* up to 6, raised by levels */
    s8 skills[6];           /* +0x4D: the special skills equipped */
    s8 skillLevels[6];
    u8 unk59[0xE];
    u8 state;               /* +0x67 */
    s8 tactics;
    u8 unk69[3];
} PartyRecord;

typedef struct {
    s32 money;              /* +0x0 */
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
    u8 unk20[3];
    u8 unk23;
    s8 items[0x100];        /* +0x24: how many of each */
    u8 unk124[0x306];
    u8 place;               /* +0x42A */
    u8 unk42B[0x112];
    u8 unk53D;
    u8 config;              /* +0x53E */
    u8 unk53F[0x11D];
    f32 gauge;              /* +0x65C */
    s32 unk660[6];
} BtlSave;

typedef struct {
    s32 memberCount;
    HandoffMember members[4];
    s32 enemyCount;         /* +0x34 */
    HandoffEnemy enemies[13];
    s32 unk1D8;
    s32 formation;          /* +0x1DC */
    s32 result;             /* +0x1E0 */
    u8 unk1E4[4];
    PartyRecord *party;     /* +0x1E8: all seven characters */
    u8 unk1EC[0x1C];
    BtlSave *save;          /* +0x208 */
    u8 unk20C[0x14];
    void *buffer;           /* +0x220: the program's work buffer */
} BtlHandoff;

#endif
