#include "common.h"

typedef struct {
    s32 pad0;
    s32 unk4;
    s32 unk8;
} Model;

typedef struct {
    u8 pad0[0x3C];
    Model *info;
} Body;

typedef struct {
    u8 pad0[2];
    s16 id;
    u8 pad4[0x20];
    Body *body;
} Actor;

typedef struct {
    s32 id;
    s32 model;
    s32 motion;
} BattleMember;

typedef struct {
    s32 id;
    s32 count;
    s32 model;
    s32 motion;
    s32 extra1Model;
    s32 extra1Motion;
    s32 extra2Model;
    s32 extra2Motion;
} BattleGroup;

typedef struct {
    s32 memberCount;
    BattleMember members[4];
    s32 groupCount;
    BattleGroup groups[4];
    s32 unkB8;
    s32 sounds[0x46];
    void *unk1D4;
    void *unk1D8;
    s32 unk1DC;
    s32 result;
    s32 data[9];
    void *save;
    s32 unk20C;
    s32 unk210;
    s32 unk214[3];
    void *files;
    s32 unk224;
} BattleParams;

typedef struct {
    s16 id;
    u8 pad2[2];
    u8 count;
    u8 pad5[3];
    Actor *actor;
    u8 padC[4];
} MonsterEntry;

typedef struct {
    s16 unk0;
    u8 pad2[0x12];
    MonsterEntry entries[4];
} MonsterGroup;

typedef struct {
    u8 pad0[0x4C];
    MonsterGroup *group;
} Encounter;

extern s32 EvtScnrFlagGet(u16);
extern Actor *PartyMemberGet(s32);
extern u8 *FldCamConfigGet(void);
extern Model *FldTreasureModelFindById(s32);
extern Model *ChrModelFindMotion(Actor *, s32);
extern s32 func_00225B00(void);
extern BattleParams *gBattleParams;
extern s32 gFontGlyphData;
extern s32 gFontGlyphMargins;
extern u8 msgFaceTexList[];
extern u8 gMenuTexList[];
extern void *gSaveData;
extern s32 D_0023A35C;
extern s32 gMembers;
extern s32 D_0023A364;
extern s32 gItemTable;
extern s32 gSkillBookTable;
extern s32 gSetSkillBookTable;
extern s32 gSkillTable;
extern s32 gMemberSkillTable;
extern s32 gSetSkillTable;

/* fills the block the battle overlay is given */
void FieldBattleParamsFill(Encounter *encounter) {
    MonsterGroup *group;
    MonsterEntry *entry;
    s32 groups;
    s32 count;
    s32 i;

    count = 0;
    gBattleParams->memberCount = 4;
    for (i = 0; i < 4; i++) {
        Actor *actor = PartyMemberGet(i);

        if (actor != 0 && EvtScnrFlagGet(actor->id + 0x84F) == 0) {
            gBattleParams->members[count].id = actor->id;
            gBattleParams->members[count].model = actor->body->info->unk4;
            gBattleParams->members[count].motion = actor->body->info->unk8;
            count++;
        }
    }
    gBattleParams->memberCount = count;
    group = encounter->group;
    gBattleParams->groupCount = 4;
    groups = 0;
    gBattleParams->unk1DC = group->unk0;
    for (i = 0, entry = group->entries; i < 4; i++, entry++) {
        Actor *actor = entry->actor;
        Model *part;
        BattleGroup *to;

        if (actor != 0) {
            to = &gBattleParams->groups[i];
            to->id = entry->id;
            to->count = entry->count;
            to->model = actor->body->info->unk4;
            to->motion = actor->body->info->unk8;
            part = ChrModelFindMotion(actor, 1);
            to->extra1Motion = part->unk8;
            to->extra1Model = part->unk4;
            part = ChrModelFindMotion(actor, 2);
            to->extra2Model = 0;
            to->extra2Motion = 0;
            if (part != 0 || (part = ChrModelFindMotion(actor, 3)) != 0) {
                to->extra2Motion = part->unk8;
                to->extra2Model = part->unk4;
            }
            groups++;
        }
    }
    gBattleParams->groupCount = groups;
    gBattleParams->unkB8 = FldTreasureModelFindById(1)->unk8;
    for (i = 0; i < 0x46; i++) {
        Model *sound = FldTreasureModelFindById(i);

        if (sound == 0) {
            gBattleParams->sounds[i] = 0;
        } else {
            gBattleParams->sounds[i] = sound->unk4;
        }
    }
    gBattleParams->save = gSaveData;
    gBattleParams->unk1D4 = msgFaceTexList;
    gBattleParams->unk1D8 = gMenuTexList;
    gBattleParams->data[0] = D_0023A35C;
    gBattleParams->data[1] = gMembers;
    gBattleParams->data[2] = D_0023A364;
    gBattleParams->data[3] = gItemTable;
    gBattleParams->data[4] = gSkillBookTable;
    gBattleParams->data[5] = gSetSkillBookTable;
    gBattleParams->data[6] = gSkillTable;
    gBattleParams->data[7] = gMemberSkillTable;
    gBattleParams->data[8] = gSetSkillTable;
    gBattleParams->unk20C = func_00225B00();
    gBattleParams->unk210 = gFontGlyphData;
    {
        s32 *from = (s32 *) (FldCamConfigGet() + 0x34);

        for (i = 0; i < 3; i++) {
            gBattleParams->unk214[i] = from[i];
        }
    }
    gBattleParams->unk224 = gFontGlyphMargins;
}
