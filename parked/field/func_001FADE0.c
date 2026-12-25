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

extern s32 func_00192360(u16);
extern Actor *func_001CEE38(s32);
extern u8 *func_001FCDD8(void);
extern Model *func_0020ED18(s32);
extern Model *func_00217028(Actor *, s32);
extern s32 func_00225B00(void);
extern BattleParams *D_00239444;
extern s32 D_00236E6C;
extern s32 D_00236E74;
extern u8 D_002397B8[];
extern u8 D_002397D0[];
extern void *D_0023A358;
extern s32 D_0023A35C;
extern s32 D_0023A360;
extern s32 D_0023A364;
extern s32 D_0023A368;
extern s32 D_0023A374;
extern s32 D_0023A378;
extern s32 D_0023A37C;
extern s32 D_0023A380;
extern s32 D_0023A384;

/* fills the block the battle overlay is given */
void func_001FADE0(Encounter *encounter) {
    MonsterGroup *group;
    MonsterEntry *entry;
    s32 groups;
    s32 count;
    s32 i;

    count = 0;
    D_00239444->memberCount = 4;
    for (i = 0; i < 4; i++) {
        Actor *actor = func_001CEE38(i);

        if (actor != 0 && func_00192360(actor->id + 0x84F) == 0) {
            D_00239444->members[count].id = actor->id;
            D_00239444->members[count].model = actor->body->info->unk4;
            D_00239444->members[count].motion = actor->body->info->unk8;
            count++;
        }
    }
    D_00239444->memberCount = count;
    group = encounter->group;
    D_00239444->groupCount = 4;
    groups = 0;
    D_00239444->unk1DC = group->unk0;
    for (i = 0, entry = group->entries; i < 4; i++, entry++) {
        Actor *actor = entry->actor;
        Model *part;
        BattleGroup *to;

        if (actor != 0) {
            to = &D_00239444->groups[i];
            to->id = entry->id;
            to->count = entry->count;
            to->model = actor->body->info->unk4;
            to->motion = actor->body->info->unk8;
            part = func_00217028(actor, 1);
            to->extra1Motion = part->unk8;
            to->extra1Model = part->unk4;
            part = func_00217028(actor, 2);
            to->extra2Model = 0;
            to->extra2Motion = 0;
            if (part != 0 || (part = func_00217028(actor, 3)) != 0) {
                to->extra2Motion = part->unk8;
                to->extra2Model = part->unk4;
            }
            groups++;
        }
    }
    D_00239444->groupCount = groups;
    D_00239444->unkB8 = func_0020ED18(1)->unk8;
    for (i = 0; i < 0x46; i++) {
        Model *sound = func_0020ED18(i);

        if (sound == 0) {
            D_00239444->sounds[i] = 0;
        } else {
            D_00239444->sounds[i] = sound->unk4;
        }
    }
    D_00239444->save = D_0023A358;
    D_00239444->unk1D4 = D_002397B8;
    D_00239444->unk1D8 = D_002397D0;
    D_00239444->data[0] = D_0023A35C;
    D_00239444->data[1] = D_0023A360;
    D_00239444->data[2] = D_0023A364;
    D_00239444->data[3] = D_0023A368;
    D_00239444->data[4] = D_0023A374;
    D_00239444->data[5] = D_0023A378;
    D_00239444->data[6] = D_0023A37C;
    D_00239444->data[7] = D_0023A380;
    D_00239444->data[8] = D_0023A384;
    D_00239444->unk20C = func_00225B00();
    D_00239444->unk210 = D_00236E6C;
    {
        s32 *from = (s32 *) (func_001FCDD8() + 0x34);

        for (i = 0; i < 3; i++) {
            D_00239444->unk214[i] = from[i];
        }
    }
    D_00239444->unk224 = D_00236E74;
}
