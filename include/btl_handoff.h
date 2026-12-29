/* What the program that starts a battle hands over, and gets back. */
#ifndef BTL_HANDOFF_H
#define BTL_HANDOFF_H

#include "common.h"
#include "field_member.h"
#include "field_save.h"
#include "btl_data.h"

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

typedef struct {
    s32 memberCount;
    HandoffMember members[4];
    s32 enemyCount;         /* +0x34 */
    HandoffEnemy enemies[13];
    s32 unk1D8;
    s32 formation;          /* +0x1DC */
    s32 result;             /* +0x1E0 */
    u8 unk1E4[4];
    SaveMember *party;      /* +0x1E8: all seven characters */
    u8 unk1EC[0x1C];
    SaveStatus *save;       /* +0x208 */
    BtlTexList *sky;        /* +0x20C: the picture of the field's sky */
    u8 *font;               /* +0x210 */
    u8 unk214[0xC];
    void *buffer;           /* +0x220: the program's work buffer */
} BtlHandoff;

extern BtlHandoff *btlHandoff;

#endif
