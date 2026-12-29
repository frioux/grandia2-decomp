/* What the program that starts a battle hands over, and gets back. */
#ifndef BTL_HANDOFF_H
#define BTL_HANDOFF_H

#include "common.h"
#include "field_member.h"
#include "field_save.h"
#include "btl_data.h"
#include "ninja.h"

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

#define ITEM_MODELS 64

typedef struct {
    s32 memberCount;
    HandoffMember members[4];
    s32 enemyCount;         /* +0x34 */
    HandoffEnemy enemies[4];
    BtlTexList *itemTextures; /* +0xB8: of the models of items */
    NJS_OBJECT *itemModels[ITEM_MODELS]; /* +0xBC */
    u8 unk1BC[0x20];
    s32 formation;          /* +0x1DC */
    s32 result;             /* +0x1E0 */
    u8 unk1E4[4];
    SaveMember *party;      /* +0x1E8: all seven characters */
    u8 unk1EC[0x1C];
    SaveStatus *save;       /* +0x208 */
    BtlTexList *sky;        /* +0x20C: the picture of the field's sky */
    u8 *font;               /* +0x210 */
    s32 richPurseMoney;     /* +0x214: what an enemy has to have to drop a purse */
    s32 purseMoney;
    u8 unk21C[4];
    void *buffer;           /* +0x220: the program's work buffer */
} BtlHandoff;

extern BtlHandoff *btlHandoff;

#endif
