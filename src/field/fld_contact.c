/* What the party runs into: monsters, people to talk to, and the treasure switch. */
#include "common.h"
#include "slots.h"
#include "field_party.h"
#include "field_evtarea.h"
#include "field_pad.h"
#include "field_treasure.h"

#define SWITCH_ON 1
#define SWITCH_NEAR 2 /* the leader is on it */
#define SWITCH_BLINK 4 /* turned over every frame while time counts */
#define SWITCH_KIND 3

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 unk0[0x4];
    u8 count;
    u8 unk5[0x3];
    FieldActorModel *model;
    u8 unkC[0x4];
} MonsterEntry;

typedef struct {
    u8 unk0[0x7];
    u8 flags;
    u8 unk8[0xC];
    MonsterEntry entries[4];
} MonsterGroup;

/* a monster on the map: the leader of its group */
typedef struct {
    u8 unk0[0x4];
    u16 state;
    u8 unk6[0x2];
    u16 flags;
    u8 unkA[0x2];
    FieldActorModel *model;
    u8 unk10[0x3C];
    MonsterGroup *group;
} Monster;

typedef struct {
    u8 unk0[0x8];
    u16 flags;
    u16 type;
    FieldActorModel *model;
    f32 unk10;
    f32 speed[3];
    f32 unk20;
    s32 heading;
    u8 unk28[0x22];
    s16 message;
} Actor;

extern s32 gFieldMonsterContactOn;
extern FieldPad *gFieldPad;
extern f32 fabsf(f32 x);
extern s32 PartyGetCount(void);
extern void VecSubDirMoveCmd(Vec4 *, f32 *, f32 *);
extern s32 EvtScnrFlagGet(s32);
extern s32 ChrTenantCountGet(void);
extern Monster *ChrTenantGet(s32);
extern void FieldBattleStart(Monster *);
extern s32 MsgBlocksPlay(void);
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern void ScriptFlagsSet(s32, s32, s32);
extern s32 gFieldBattleStartedByContact;
extern s32 D_00239364;
extern u8 *gSaveData;
extern u8 gMsgStateFlags;
extern Actor *gFieldTalkActor;
extern s32 gFieldTalkHeading;
/* where the actor was facing */
extern s32 gFieldTalkTurning;
extern f32 VuVecDot(Vec4 *, Vec4 *);
extern void ChrObjSetMotionMoveCmd(FieldActorModel *, s32, f32);
extern void ChrTurnToPlayer(Actor *);
extern void MsgRequest(u16, s32);
extern s32 ChrTalkApproach(f32 *);
extern s32 gFieldInputLock;
s32 EvtAreaGetCount(void);
EvtArea *EvtAreaGet(s32);
FldTreasure *FldTreasureGet(s16);
FieldActorModel *FldObjGet(s32);
void *SndAlloc(s32);
void SndPlayAt(void *, s32, u8 *);
extern s32 gFldTreasureTaking;
extern s32 gFldTreasureTakeFrame;
extern FldTreasure *gFldTreasureTaken;
s32 FldTreasureTakeStep(FldTreasure *, s32);
void SaveItemAdd(s32);
void MsgItemChoice(s16, s16, s16);
void SaveGoldAdd(s32);
void MsgShowNumber(s32);
void SaveFlagWrite(s32, s32);

void FieldMonsterContactSet(s32 value) {
    gFieldMonsterContactOn = value;
}

s32 FieldMonsterContactGet(void) {
    return gFieldMonsterContactOn;
}

/* Which party members touch `model`: bit 0 when any does, bit 4 + i for
 * member i. */
s32 FieldModelTouchesParty(FieldActorModel *model) {
    s32 mask = 0;
    s32 i;
    s32 count;

    count = PartyGetCount();

    for (i = 0; i < count; i++) {
        FieldActor *member = PartyMemberGet(i);

        if (member == 0) {
            break;
        }
        if (!(member->attr & 0x1000)) {
            f32 *from = model->pos;
            f32 *to = member->model->pos;
            f32 reach = model->radius;
            f32 radius = member->model->radius;
            Vec4 delta;
            f32 distance;
            f32 height;
            f32 dx;

            reach *= 0.5f;
            if (reach > 100.0f) {
                reach = 100.0f;
            }
            if (reach < 40.0f) {
                reach = 40.0f;
            }
            VecSubDirMoveCmd(&delta, from, to);
            dx = delta.x;
            height = delta.y;
            delta.w = 0;
            distance = sqrtf(dx * dx + delta.z * delta.z);
            if (!(radius + reach < fabsf(height + model->centre[1] - 90.0f)) && distance < radius + 40.0f) {
                mask |= 1 | (1 << (i + 4));
            }
        }
    }
    return mask;
}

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
                            FieldActor *leader = PartyMemberGet(0);
                            FieldActorModel *body = leader->model;
                            f32 x = body->pos[0];
                            f32 z = body->pos[2];
                            if ((monster->model->pos[0] - x) * leader->vector[0] + (monster->model->pos[2] - z) * leader->vector[2] < 0.0f) {
                                ScriptFlagsSet(0x1A, 0x30, 0x20);
                            }
                        }
                    } else {
                        ScriptFlagsSet(0x1A, 0x30, 0x20);
                    }
                }
            } while (0);
            gFieldBattleStartedByContact = 1;
            D_00239364 = 0;
            FieldBattleStart(monster);
            return;
        }
        for (j = 1; j < 4; j++) {
            MonsterEntry *entry = &monster->group->entries[j];
            FieldActorModel *model;
            if (entry->count == 0) continue;
            model = entry->model;
            if (model == 0) break;
            if (model->flags & 8) continue;
            touch = FieldModelTouchesParty(model);
            if (!(touch & 1)) continue;
            if (monster->state == 0) {
                ScriptFlagsSet(0x1A, 0x30, 0x10);
                gFieldBattleStartedByContact = 1;
                D_00239364 = 0;
                FieldBattleStart(monster);
                break;
            }
            if (touch & 0x10) {
                ScriptFlagsSet(0x1A, 0x30, 0x10);
            }
            gFieldBattleStartedByContact = 1;
            D_00239364 = 0;
            FieldBattleStart(monster);
            break;
        }
    }
}

/* the nearest actor the leader is touching that has something to say */
Actor *FieldFindTalkTarget(void) {
    f32 best = 1000.0f;
    Actor *nearest;
    s32 found = 0;
    s32 i;
    u32 present = 2; /* in a variable: the tests stay apart */
    FieldActor *leader = PartyMemberGet(0);
    s32 count = ChrTenantCountGet();
    Vec4 delta;

    for (i = 0; i < count; i++) {
        Actor *actor = ChrTenantGet(i);

        u16 flags = actor->flags;

        if ((flags & present) && (flags & 0x1000)) {
          if (!(flags & 0x10) && actor->message != 0) {
            f32 reach = leader->model->radius;
            f32 other = actor->model->radius;
            f32 distance;

            VecSubDirMoveCmd(&delta, leader->model->pos, actor->model->pos);
            delta.w = 0;
            distance = sqrtf(VuVecDot(&delta, &delta));
            if (distance < reach + other && distance < best) {
                best = distance;
                nearest = actor;
                found++;
            }
          }
        }
    }
    return found ? nearest : NULL;
}

/* the leader talking to the actor in front: starts its message, turns both, and
   puts the actor back afterwards */
void FieldTalk(void) {
    if (ScriptFlagTestBit(0x1E, 4, 1) != 0) {
        return;
    }
    if (MsgBlocksPlay() == 0 && (gFieldPad->pressed & 4)) {
        Actor *actor = FieldFindTalkTarget();
        s32 i;

        if (actor == NULL) {
            return;
        }
        for (i = 0; i < 4; i++) {
            FieldActor *member = PartyMemberGet(i);

            if (member != NULL) {
                member->vector[0] = 0;
                member->vector[1] = 0;
                member->vector[2] = 0;
                member->speed = 0;
                member->model->motion = 1;
                member->model->frame = 0;
            }
        }
        actor->speed[1] = 0;
        actor->speed[2] = 0;
        actor->unk20 = 0;
        actor->speed[0] = 0;
        if (actor->type & 2) {
            ChrObjSetMotionMoveCmd(actor->model, 6, actor->speed[1]);
        } else {
            ChrObjSetMotionMoveCmd(actor->model, 5, actor->speed[1]);
        }
        actor->model->frame = 0;
        actor->flags |= 0x140;
        gFieldTalkHeading = (u16) actor->heading;
        if (actor->flags & 0x200) {
            ChrTurnToPlayer(actor);
        }
        gFieldTalkActor = actor;
        actor->model->ang[1] = (actor->heading - 0x8000) & 0xFFFF;
        gSaveData[0x22] |= 1;
        MsgRequest(actor->message, 0);
        gFieldTalkTurning = 1;
    } else if (MsgBlocksPlay() == 0) {
        Actor *actor = gFieldTalkActor;

        if (actor != NULL) {
            actor->flags = (actor->flags & ~0x140) | 0x80;
            actor->heading = gFieldTalkHeading;
            actor->model->ang[1] = (gFieldTalkHeading - 0x8000) & 0xFFFF;
            if (actor->type & 2) {
                ChrObjSetMotionMoveCmd(actor->model, 4, 0.0f);
            } else {
                ChrObjSetMotionMoveCmd(actor->model, 1, 0.0f);
            }
            gFieldTalkActor = NULL;
            gSaveData[0x22] &= 0xFE;
            PartyMemberGet(0);
        }
    } else if (gFieldTalkActor != NULL && EvtScnrFlagGet(0x8F0) == 0 && !(gMsgStateFlags & 2) && gFieldTalkTurning != 0) {
        gFieldTalkTurning = ChrTalkApproach(gFieldTalkActor->model->pos);
    }
}

/* One frame of the switches the leader can step near. */
void FldTreasureSwitchTick(void) {
    FieldActorModel *leader;
    f32 radius;
    f32 *pos;
    s32 lock;
    s32 i;
    FldTreasure *item;
    s16 state;
    s32 was;

    leader = PartyMemberGet(0)->model;
    radius = leader->radius;
    pos = leader->pos;
    lock = gFieldInputLock;
    for (i = 0; (item = FldTreasureGet(i)) != 0; i++) {
        Vec4 d;
        f32 dist, range;
        u8 *to;

        if (item->kind != SWITCH_KIND) {
            continue;
        }
        if (lock & 1) {
            item->state &= 0xFFFF & ~(SWITCH_NEAR | SWITCH_BLINK);
            continue;
        }
        if (!(item->state & SWITCH_ON)) {
            continue;
        }
        to = item->model + 8;
        range = radius + item->radius;
        VecSubDirMoveCmd(&d, pos, to);
        d.w = 0.0f;
        dist = sqrtf(VuVecDot(&d, &d));
        if (dist < range) {
            if (!(item->state & SWITCH_NEAR)) {
                if (!(gFieldInputLock & 1)) {
                    SndPlayAt(SndAlloc(8), 8, item->model + 8);
                    item->time = 0;
                }
                item->state |= SWITCH_NEAR;
            }
            state = item->state;
            item->state |= SWITCH_BLINK;
            do { /* matching quirk */
                was = state;
            } while (0);
            if (!(dist < range * 0.5f) && item->time < 30) {
                if (was & SWITCH_BLINK) {
                    item->state = was & (0xFFFF & ~SWITCH_BLINK);
                } else {
                    item->state = was | SWITCH_BLINK;
                }
                item->time++;
            }
        } else {
            state = item->state;
            if (item->time > 0) {
                if (state & SWITCH_BLINK) {
                    item->state = state & (0xFFFF & ~SWITCH_BLINK);
                } else {
                    item->state = state | SWITCH_BLINK;
                }
                item->time--;
            } else {
                item->state &= 0xFFFF & ~(SWITCH_NEAR | SWITCH_BLINK);
            }
        }
        if (range < dist) {
            continue;
        }
        /* matching quirk: the loop raises the weight of k */
        do {
        if (item->kind == SWITCH_KIND && (item->state & SWITCH_ON)) {
            s32 n = EvtAreaGetCount();
            s32 k;

            for (k = 0; k < n; k++) {
                EvtArea *a = EvtAreaGet(k);
                FieldActorModel *link;

                if (a->target != 2) {
                    continue;
                }
                link = a->link;
                if (link == 0 || !(((FieldActorModel *)link)->attr & 0x20)) {
                    continue;
                }
                if (link != FldObjGet(item->flag)) {
                    continue;
                }
                if (PartyMemberGet(0)->model->motion > 10) {
                    item->state &= 0xFFFF & ~SWITCH_ON;
                }
            }
        }
        } while (0);
    }
}

/* Takes what the leader reaches for, and finishes what was taken. */
void FldTreasureTakeUpdate(void) {
    f32 reach;
    FieldActor *leader;
    FldTreasure *item, *found;
    f32 best;
    s32 i;

    if (gFldTreasureTaking != 0) {
        s32 done = FldTreasureTakeStep(gFldTreasureTaken, gFldTreasureTakeFrame);

        gFldTreasureTakeFrame++;
        if (done == 1) {
            gFldTreasureTaking = 0;
            gFldTreasureTakeFrame = 0;
            switch (gFldTreasureTaken->kind) {
            case 0:
                if (gFldTreasureTaken->open != 1) {
                    gFldTreasureTaken->state &= 0xFFFE;
                }
                break;
            case 1:
                if (gFldTreasureTaken->open != 1) {
                    gFldTreasureTaken->state &= 0xFFFE;
                }
                break;
            }
        }
        return;
    }
    if (!(gFieldPad->pressed & 4)) {
        return;
    }
    if (MsgBlocksPlay() == 1) {
        return;
    }
    best = -1.0f;
    leader = PartyMemberGet(0);
    found = 0;
    for (i = 0; (item = FldTreasureGet(i)) != 0; i++) {
        Vec4 d;
        f32 radius, dist;

        if ((item->state & 3) != 3) {
            continue;
        }
        if (item->state & 8) {
            continue;
        }
        radius = item->radius;
        reach = 40.0f;
        reach = 40.0f;
        VecSubDirMoveCmd(&d, leader->model->pos, item->model + 8);
        d.w = 0.0f;
        if (90.0f < __builtin_fabsf(d.y + 60.0f)) {
            continue;
        }
        d.y = 0.0f;
        dist = sqrtf(VuVecDot(&d, &d));
        if (dist < radius + reach) {
            if (best < 0.0f) {
                best = dist;
                found = item;
            } else if (dist < best) {
                best = dist;
                found = item;
            }
        }
    }
    if (found != 0) {
        gFldTreasureTaken = found;
        gFldTreasureTaking = 1;
        if (!(found->state & 8)) {
            switch (found->kind) {
            case 0:
                if (found->gives[0] != 0) {
                    SaveItemAdd(found->gives[0]);
                }
                if (found->gives[1] != 0) {
                    SaveItemAdd(found->gives[1]);
                }
                if (found->gives[2] != 0) {
                    SaveItemAdd(found->gives[2]);
                }
                MsgItemChoice(found->gives[0], found->gives[1], found->gives[2]);
                SaveFlagWrite(found->flag, 1);
                found->state |= 8;
                break;
            case 1:
                SaveGoldAdd(found->gives[0]);
                MsgShowNumber(found->gives[0]);
                SaveFlagWrite(found->flag, 1);
                found->state |= 8;
                break;
            default:
                gFldTreasureTaking = 0;
                if (found->kind == 2) {
                    MsgRequest(0x3F00, 0);
                }
                break;
            }
        }
    }
}
