#include "common.h"

typedef struct {
    u8 pad0[4];
    u32 flags;
    f32 position[3];
    f32 pad14;
} Model;

typedef struct {
    u8 pad0[4];
    u8 count;
    u8 pad5[3];
    Model *model;
    u8 padC[4];
} MonsterEntry;

typedef struct {
    u8 pad0[7];
    u8 flags;
    u8 pad8[0xC];
    MonsterEntry entries[4];
} MonsterGroup;

/* a monster on the map: the leader of its group */
typedef struct {
    u8 pad0[4];
    u16 state;
    u8 pad6[2];
    u16 flags;
    u8 padA[2];
    Model *model;
    u8 pad10[0x3C];
    MonsterGroup *group;
} Monster;

typedef struct {
    u8 pad0[8];
    f32 position[3];
} Body;

typedef struct {
    u8 pad0[0x14];
    f32 facing[3];
    u8 pad20[4];
    Body *body;
} Member;

extern s32 EvtScnrFlagGet(s32);
extern Member *PartyMemberGet(s32);
extern s32 ChrTenantCountGet(void);
extern Monster *ChrTenantGet(s32);
extern s32 FieldModelTouchesParty(Model *);
extern void FieldBattleStart(Monster *);
extern s32 MsgBlocksPlay(void);
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern void ScriptFlagsSet(s32, s32, s32);
extern s32 gFieldMonsterContactOn;
extern s32 D_00239360;
extern s32 D_00239364;

/* starts a battle when the party touches a monster; flag byte 0x1A takes the
 side that is surprised */
void FieldMonsterContact(void) {
    s32 count;
    s32 i;
    s32 j;
    if (gFieldMonsterContactOn == 0 || ScriptFlagTestBit(0x19, 0, 1) != 0 || EvtScnrFlagGet(0x8F0) == 1 || MsgBlocksPlay() == 1) {
        return;
    }
    count = ChrTenantCountGet();
    ScriptFlagsSet(0x1A, 0x30, 0);
    for (i = 0; i < count; i++) {
        Monster *monster = ChrTenantGet(i);
        s32 touch;
        if (monster == 0) continue;
        if (!(monster->flags & 0x10)) continue;
        if (!(monster->flags & 0x1000)) continue;
        if (!(monster->flags & 2)) continue;
        if (!(monster->group->flags & 1)) continue;
        touch = FieldModelTouchesParty(monster->model);
        if (monster->model->flags & 8) continue;
        if (touch & 1) {
            do {
                if (monster->state != 0) {
                    if (touch & 0x10) {
                        if (monster->state != 2) {
                            ScriptFlagsSet(0x1A, 0x30, 0x10);
                        } else {
                            Member *leader = PartyMemberGet(0);
                            Body *body = leader->body;
                            f32 x = body->position[0];
                            f32 z = body->position[2];
                            if ((monster->model->position[0] - x) * leader->facing[0] + (monster->model->position[2] - z) * leader->facing[2] < 0.0f) {
                                ScriptFlagsSet(0x1A, 0x30, 0x20);
                            }
                        }
                    } else {
                        ScriptFlagsSet(0x1A, 0x30, 0x20);
                    }
                }
            } while (0);
            D_00239360 = 1;
            D_00239364 = 0;
            FieldBattleStart(monster);
            return;
        }
        for (j = 1; j < 4; j++) {
            MonsterEntry *entry = &monster->group->entries[j];
            Model *model;
            if (entry->count == 0) continue;
            model = entry->model;
            if (model == 0) break;
            if (model->flags & 8) continue;
            touch = FieldModelTouchesParty(model);
            if (!(touch & 1)) continue;
            if (monster->state == 0) {
                ScriptFlagsSet(0x1A, 0x30, 0x10);
                D_00239360 = 1;
                D_00239364 = 0;
                FieldBattleStart(monster);
                break;
            }
            if (touch & 0x10) {
                ScriptFlagsSet(0x1A, 0x30, 0x10);
            }
            D_00239360 = 1;
            D_00239364 = 0;
            FieldBattleStart(monster);
            break;
        }
    }
}
