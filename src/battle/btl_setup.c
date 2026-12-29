/* Loading a battle's set up, freeing its memory, and the party's and enemies' records in and out. */
#include "common.h"
#include "slots.h"
#include "btl_actor.h"
#include "btl_handoff.h"

#define READ_LEVELS(out)                                                                                               \
    {                                                                                                                  \
        s32 j;                                                                                                         \
        for (j = 0; j < 6; j++) {                                                                                      \
            out[0] = UtilReadInt(&cursor, 0);                                                                          \
            out[1] = UtilReadInt(&cursor, 0);                                                                          \
            out += 4;                                                                                                  \
        }                                                                                                              \
    }                                                                                                                  \
    UtilReadInt(&cursor, 1);
#define ADD(v, n, max)  \
    v += n;             \
    if (v < 0) {        \
        v = 0;          \
    } else if (v > max) { \
        v = max;        \
    }

typedef struct {
    s32 formation;
    s32 place;
    s32 pace;
    s32 unkC;
    u8 members[4]; /* +0x10 */
    u8 enemies[8]; /* +0x14 */
} StageSetup;

typedef struct {
    s32 count;
    s32 item;
} RewardDrop;

/* what a won battle gives */
typedef struct {
    s32 experience;         /* +0x0 */
    u8 unk4[0xC];
    RewardDrop drops[8];    /* +0x10 */
} BtlReward;

typedef struct {
    f32 gauge;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Char3Gauge;

typedef struct {
    s32 experience;
    s16 gain4;
    s16 gain[8];
    u8 gainLevel;
} LevelRow;

typedef struct {
    u8 pad0[0xC];
    f32 x;                  /* +0xC */
    u8 pad10[4];
    f32 z;                  /* +0x14 */
} CameraView;

extern s32 btlAbortStatus;
extern s32 btlStartMode;
extern void *btlWorkBuffer;
extern void *btlTextureMemory;
extern u8 *btlEggSpells;
extern u8 *btlChrSkills;
extern void *btl3dWork;
extern void *btlMatrixStack;
extern void *btlNodeShapeBuffer;
extern void BtlMovieExit(void);
extern void SoundStopAll(void);
extern void BattlePoolFreeAll(void);
extern volatile u32 btlFlags;
extern BtlHandoff *btlHandoff;
extern BtlSave btlSaveStatus;
extern StageSetup btlStageSetup;
extern s32 btlEnemyAltSet;
extern s32 btlEnemyRemapped;
extern s32 btlFormationOverride;
extern s32 btlCommonBank;
extern char btlCommonBankFile[];
extern s32 BtlFileLoad(char *name, void *buffer);
extern MemberData btlParty[4];
extern u8 btlSetupParty[4];
extern s32 btlRageDisabled;
extern EnemyData btlEnemies[8];
extern u8 btlSetupEnemies[8];
extern Actor btlUnits[];
extern s32 btlUnitHeldItem[4];
extern s32 btlPhase;
extern BtlReward btlReward;
extern Char3Gauge btlChar3Gauge;
extern LevelRow (*gLevelTables)[99];
extern Actor btlEnemyUnits[];
extern CameraView btlCameraView;
extern s32 btlActingUnit;
extern s32 btlEnemiesLeft;
extern s32 btlCameraFacingYaw;
extern void BtlSchedActStart(Actor *);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlHudComboPopupAdd(s32);
extern s32 SePlay(s32, s32);

void BtlPartyLevelUp(void);

void BtlFreeMemory(void) {
    if (btlAbortStatus >= -1) {
        BtlMovieExit();
        SoundStopAll();
        BattlePoolFreeAll();
    }
    if (btlStartMode == 0) {
        memFree(btl3dWork);
        memFree(btlTextureMemory);
        func_0025E1F8();
        func_00258FB8();
        memFree(btlChrSkills);
        memFree(btlEggSpells);
    }
    memFree(btlMatrixStack);
    memFree(btlNodeShapeBuffer);
    if (btlWorkBuffer != 0) {
        memFree(btlWorkBuffer);
    }
    njSetVSyncFunction(0);
    thSetDrawFrameCallback(0);
    NO_TAIL_CALL();
}

/* Reads a decimal number from the battle configuration text, and with
 * `skip` 1 the rest of its line. */
s32 UtilReadInt(char **cursor, s32 skip) {
    s32 value = 0;
    u32 zero;

    while (**cursor == ' ' || **cursor == '\t') {
        (*cursor)++;
    }
    while ((u8)(**cursor - '0') < 10) {
        zero = '0';
        value *= 10;
        value = value - zero + **cursor;
        (*cursor)++;
    }
    if (skip == 1) {
        while (**cursor != '\n') {
            ++*cursor;
        }
        ++*cursor;
    }
    return value;
}

/* Copies the next word of the battle configuration text and skips the rest of
 * its line. */
void UtilReadWord(char **cursor, char *out) {
    while (**cursor == ' ' || **cursor == '\t') {
        (*cursor)++;
    }
    while (**cursor != ' ' && **cursor != '\t' && **cursor != '\n') {
        *out++ = **cursor;
        ++*cursor;
    }
    *out = 0;
    while (**cursor != '\n') {
        (*cursor)++;
    }
    (*cursor)++;
}

/* Fills the options, the stage, the party and the enemies of a battle: from
 * what the field hands over, or for the debug start from a text file. */
void BtlSetupLoad(void) {
    btlEnemyRemapped = 0;
    btlEnemyAltSet = 0;
    btlFormationOverride = 0;
    if (btlStartMode != 0) {
        s32 i;
        s32 j;
        s32 n;

        btlSaveStatus = *btlHandoff->save;
        for (i = 0; i < 4; i++) {
            btlStageSetup.members[i] = 0;
        }
        for (i = 0; i < 8; i++) {
            btlStageSetup.enemies[i] = 0;
        }
        for (i = 0; i < btlHandoff->memberCount; i++) {
            btlStageSetup.members[i] = btlHandoff->members[i].id;
        }
        n = 0;
        for (i = 0; i < btlHandoff->enemyCount; i++) {
            for (j = 0; j < btlHandoff->enemies[i].count; j++) {
                if (btlHandoff->enemies[i].id > 200) {
                    btlHandoff->enemies[i].id -= 100;
                    btlEnemyAltSet = 1;
                }
                switch (btlHandoff->enemies[i].id) {
                case 106:
                    btlHandoff->enemies[i].id = 17;
                    btlEnemyRemapped = 1;
                    btlFormationOverride = 47;
                    break;
                case 107:
                    btlHandoff->enemies[i].id = 58;
                    btlEnemyRemapped = 1;
                    break;
                case 108:
                    btlHandoff->enemies[i].id = 26;
                    btlEnemyRemapped = 1;
                    break;
                }
                btlStageSetup.enemies[n++] = btlHandoff->enemies[i].id;
            }
        }
        btlFlags = 0x240000;
        btlStageSetup.formation = btlHandoff->formation;
        btlStageSetup.place = btlSaveStatus.place;
        btlStageSetup.pace = (btlSaveStatus.config & 0x30) >> 4;
    } else {
        char *cursor;
        char *file;
        s32 item;

        file = (*((char *(**)(s32))memAllocSlot))(0x2000);
        if (!BtlFileLoad(STR_00166218, file)) {
            memFree(file);
            return;
        }
        cursor = file;
        UtilReadInt(&cursor, 1);
        UtilReadInt(&cursor, 1);
        btlCommonBank = UtilReadInt(&cursor, 0);
        UtilReadWord(&cursor, btlCommonBankFile);
        btlStageSetup.formation = UtilReadInt(&cursor, 1);
        btlStageSetup.place = UtilReadInt(&cursor, 1);
        btlStageSetup.pace = UtilReadInt(&cursor, 1);
        btlFlags = 0x40000;
        if (UtilReadInt(&cursor, 1)) {
            btlFlags |= 0x200000;
        }
        if (UtilReadInt(&cursor, 1)) {
            btlFlags |= 0x400000;
        }
        if (UtilReadInt(&cursor, 1)) {
            btlFlags |= 0x800000;
        }
        if (!UtilReadInt(&cursor, 1)) {
            btlFlags |= 0x100000;
        }
        UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[0] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[1] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[2] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[3] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[4] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[5] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[6] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[7] = UtilReadInt(&cursor, 1);
        UtilReadInt(&cursor, 1);
        btlStageSetup.members[0] = UtilReadInt(&cursor, 1);
        btlStageSetup.members[1] = UtilReadInt(&cursor, 1);
        btlStageSetup.members[2] = UtilReadInt(&cursor, 1);
        btlStageSetup.members[3] = UtilReadInt(&cursor, 1);
        UtilReadInt(&cursor, 1);
        {
            s32 i;
            for (i = 0; i < 4; i++) {
                UnitSheet *sheet = &btlUnits[i].sheet;
                s32 j;

                UtilReadInt(&cursor, 1);
                sheet->experience = UtilReadInt(&cursor, 1);
                sheet->equip[0] = UtilReadInt(&cursor, 1);
                sheet->equip[1] = UtilReadInt(&cursor, 1);
                sheet->equip[2] = UtilReadInt(&cursor, 1);
                sheet->equip[3] = UtilReadInt(&cursor, 1);
                sheet->equip[4] = UtilReadInt(&cursor, 1);
                sheet->egg = UtilReadInt(&cursor, 1);
                for (j = 0; j < 6; j++) {
                    sheet->skills[j] = UtilReadInt(&cursor, 0);
                    sheet->skillLevels[j] = UtilReadInt(&cursor, 0);
                }
                UtilReadInt(&cursor, 1);
            }
        }
        UtilReadInt(&cursor, 1);
        {
            s32 i;
            u8 *level = btlChrSkills + 0x18;

            for (i = 0; i < 13; i++) {
                READ_LEVELS(level)
            }
        }
        UtilReadInt(&cursor, 1);
        {
            s32 i;
            u8 *level = btlEggSpells + 0x48;

            for (i = 1; i < 5; i++) {
                UtilReadInt(&cursor, 1);
                READ_LEVELS(level)
                READ_LEVELS(level)
                READ_LEVELS(level)
            }
            for (; i < 11; i++) {
                s32 j;

                for (j = 0; j < 18; j++) {
                    level[1] = 0;
                    level[0] = 0;
                    level += 4;
                }
            }
        }
        UtilReadInt(&cursor, 1);
        if (UtilReadInt(&cursor, 1)) {
            do {
                item = UtilReadInt(&cursor, 0);
                btlSaveStatus.items[item] = UtilReadInt(&cursor, 1);
            } while (item != 0);
        } else {
            btlSaveStatus.items[0] = 1;
        }
        memFree(file);
        btlSaveStatus.unk4 = 1234567;
        btlSaveStatus.unk8 = 12345;
        btlSaveStatus.unkC = 12345;
        btlSaveStatus.money = 0;
        btlSaveStatus.unk23 = 0;
        btlSaveStatus.unk10[0] = 0;
        btlSaveStatus.unk10[1] = 0;
        btlSaveStatus.unk10[2] = 0;
        btlSaveStatus.unk10[3] = 0;
        btlSaveStatus.gauge = 0.0f;
        btlSaveStatus.unk53D = 0xC0;
    }
    btlStageSetup.unkC = 0;
}

/* Gives each character of the party a slot of its own. */
void BtlPartyRecordsInit(void) {
    MemberData *slot;
    u8 *code;
    s32 i;
    s32 j;

    slot = btlParty;
    code = btlSetupParty;
    for (i = 0; i < 4; i++, slot++) {
        slot->index = i;
        slot->character = 0;
    }
    btlRageDisabled = 0;
    for (i = 0; i < 4; i++, code++) {
        if (*code != 0) {
            slot = btlParty;
            for (j = 0; j < 4; j++) {
                if (slot->character == 0) {
                    slot->character = *code;
                    if (*code == 2) {
                        btlRageDisabled = 1;
                    }
                    break;
                }
                if (slot->character == *code) {
                    break;
                }
                slot++;
            }
        }
    }
}

/* Gives each kind of enemy in the encounter's list a slot of its own. */
void BtlEnemyRecordsInit(void) {
    EnemyData *slot;
    u8 *code;
    s32 i;
    s32 j;

    code = btlSetupEnemies;
    slot = btlEnemies;
    for (i = 0; i < 8; i++, slot++) {
        slot->index = i;
        slot->kind = 0;
    }
    for (i = 0; i < 8; i++, code++) {
        if (*code != 0) {
            slot = btlEnemies;
            for (j = 0; j < 8; j++) {
                if (slot->kind == 0) {
                    slot->kind = *code;
                    break;
                }
                if (slot->kind == *code) {
                    break;
                }
                slot++;
            }
        }
    }
}

/* Writes the party back to the save data after a battle: health, items won,
   the experience gauge. */
void BtlResultsStore(void) {
    Actor *unit;
    SaveMember *member;
    UnitSheet *sheet;
    s32 id;
    s32 i;
    s32 j;
    s32 k;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life > 0) {
            sheet = &unit->sheet;
            member = ((MemberData *)unit->data)->record;
            member->hp = sheet->hp;
            member->mp = sheet->mp;
            member->sp = sheet->sp;
            member->equip[0] = sheet->equip[0];
            member->equip[1] = sheet->equip[1];
            member->equip[2] = sheet->equip[2];
            member->equip[3] = sheet->equip[3];
            member->equip[4] = sheet->equip[4];
            member->equip[5] = sheet->egg;
            member->status = sheet->status & ~0xE;
            member->ai = sheet->tactics;
        }
    }
    for (i = 4, unit = &btlUnits[4]; i < 12; i++, unit++) {
        if (unit->life == 1) {
            id = ((MemberData *)unit->data)->character;
            for (j = 0; j < btlHandoff->enemyCount; j++) {
                if ((id == btlHandoff->enemies[j].id) && (btlHandoff->enemies[j].count > 0)) {
                    break;
                }
            }
            if (j < btlHandoff->enemyCount) {
                btlHandoff->enemies[j].count--;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (btlUnitHeldItem[i] > 0) {

            btlSaveStatus.items[btlUnitHeldItem[i]] += 1;
            if (btlSaveStatus.items[btlUnitHeldItem[i]] < 0) {
                btlSaveStatus.items[btlUnitHeldItem[i]] = 0;
            } else if (btlSaveStatus.items[btlUnitHeldItem[i]] > 99) {
                btlSaveStatus.items[btlUnitHeldItem[i]] = 99;
            }
            btlUnitHeldItem[i] = 0;
        }
    }
    if (btlPhase == 2) {
        for (k = 0; (k < 8) && (btlReward.drops[k].count != 0); k++) {
            do {
            } while (0); /* matching quirk */
            btlSaveStatus.items[btlReward.drops[k].item] += btlReward.drops[k].count;
            if (btlSaveStatus.items[btlReward.drops[k].item] < 0) {
                btlSaveStatus.items[btlReward.drops[k].item] = 0;
            } else if (btlSaveStatus.items[btlReward.drops[k].item] > 99) {
                btlSaveStatus.items[btlReward.drops[k].item] = 99;
            }
        }
    }
    if ((btlChar3Gauge.unk8 > 0) || (btlRageDisabled != 0)) {
        btlSaveStatus.gauge = 0;
    } else {
        btlSaveStatus.gauge = btlChar3Gauge.gauge;
    }
    *btlHandoff->save = btlSaveStatus;
    if (btlPhase == 2) {
        BtlPartyLevelUp();
    }
}

/* Gives the party its experience and raises the levels it reaches. */
void BtlPartyLevelUp(void) {
    SaveMember *member = btlHandoff->party;
    LevelRow *next;
    s32 i;

    for (i = 0; i < 7; i++, member++) {
        if (member->hp > 0) {
            ADD(member->exp, btlReward.experience, 9999999);
            if (member->level < 99) {
                next = gLevelTables[0] + member->level + i * 99;
                while (member->level < 99 && member->exp >= next->experience) {
                    member->level++;
                    ADD(member->maxHp, next->gain4, 9999);
                    ADD(member->maxMp, next->gain[0], 999);
                    ADD(member->maxSp, next->gain[1], 999);
                    ADD(member->str, next->gain[2], 999);
                    ADD(member->sta, next->gain[3], 999);
                    ADD(member->agi, next->gain[4], 999);
                    ADD(member->run, next->gain[5], 999);
                    ADD(member->mgp, next->gain[6], 999);
                    ADD(member->mrg, next->gain[7], 999);
                    ADD(member->skillMax, next->gainLevel, 6);
                    next++;
                }
                if (member->level < 99) {
                    member->nextExp = next->experience - member->exp;
                } else {
                    member->nextExp = 0;
                }
            }
        }
    }
}

/* Ends the battle well: the enemies vanish and the party celebrates. */
void BtlForceVictory(void) {
    Actor *unit;
    s32 i;
    s32 first;

    for (i = 7, unit = btlEnemyUnits; i >= 0; i--, unit++) {
        if (unit->life >= 2) {
            unit->speed = 0.5f;
            unit->push = 0;
            unit->sheet.hp = 0;
            unit->flags = 8;
            if (btlActingUnit == 12) {
                BtlSchedActStart(unit);
            }
            BtlUnitSetState(unit, 2);
            {
                s32 id = unit->index;

                unit->queued = 0x80;
                unit->nextStep = 1;
                BtlHudComboPopupAdd(id);
            }
            unit->turnPhase = 0;
            unit->charge = 1.0f;
            SePlay(0x15, 0);
            btlEnemiesLeft--;
        }
    }
    btlCameraFacingYaw = ((s32)(atan2f(btlCameraView.x, btlCameraView.z) * 65536.0 / 6.283184) - 0x8000) & 0xFFFF;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->life >= 0x40) {
            break;
        }
    }
    BtlUnitSetState(unit, 0x83);
    first = i;
    unit->rate = 0.0f;
    unit->sheet.status &= ~6;
    unit->speed = 0.5f;
    for (i++, unit++; i < 4; i++, unit++) {
        if (unit->life >= 0x40) {
            unit->rate = 0.0f;
            unit->sheet.status &= ~6;
            if (i != first) {
                if (unit->life >= 0x80) {
                    BtlUnitSetState(unit, 0x82);
                } else {
                    unit->queued = 0x82;
                    unit->nextStep = 0;
                }
                unit->target = first;
            }
        }
    }
    btlPhase = 0x81;
}
