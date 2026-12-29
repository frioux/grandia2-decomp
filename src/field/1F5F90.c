#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    u8 pad0[8];
    f32 position[3];
    u8 pad14[4];
    s32 heading;
    u8 pad1C[0x1C];
    s16 motion;
    u8 pad3A[6];
    f32 frame;
    u8 pad44[0x1C];
    f32 radius;
} Model;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u16 type;
    Model *model;
    f32 unk10;
    f32 speed[3];
    f32 unk20;
    s32 heading;
    u8 pad28[0x22];
    s16 message;
} Actor;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 speed[3];
    u8 pad20[4];
    Model *model;
} Member; /* one of the party */

typedef struct {
    u8 pad0[0x10];
    u32 pressed;
} Pad;

extern Pad *gFieldPad;
extern u8 *gSaveData;
extern u8 gMsgStateFlags;
extern Actor *gFieldTalkActor;
extern s32 gFieldTalkHeading; /* where the actor was facing */
extern s32 gFieldTalkTurning; /* still turning to face the leader */

extern s32 ScriptFlagTestBit(s32, s32, s32);
extern s32 MsgBlocksPlay(void);
extern Member *PartyMemberGet(s32);
extern s32 ChrTenantCountGet(void);
extern Actor *ChrTenantGet(s32);
extern void VecSubDirMoveCmd(Vec4 *, f32 *, f32 *);
extern f32 VuVecDot(Vec4 *, Vec4 *);
extern void ChrObjSetMotionMoveCmd(Model *, s32, f32);
extern void ChrTurnToPlayer(Actor *);
extern void MsgRequest(u16, s32);
extern s32 EvtScnrFlagGet(s32);
extern s32 ChrTalkApproach(f32 *);

/* the nearest actor the leader is touching that has something to say */
Actor *FieldFindTalkTarget(void) {
    f32 best = 1000.0f;
    Actor *nearest;
    s32 found = 0;
    s32 i;
    u32 present = 2; /* in a variable: the tests stay apart */
    Member *leader = PartyMemberGet(0);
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

            VecSubDirMoveCmd(&delta, leader->model->position, actor->model->position);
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
            Member *member = PartyMemberGet(i);

            if (member != NULL) {
                member->speed[0] = 0;
                member->speed[1] = 0;
                member->speed[2] = 0;
                member->unk10 = 0;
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
        actor->model->heading = (actor->heading - 0x8000) & 0xFFFF;
        gSaveData[0x22] |= 1;
        MsgRequest(actor->message, 0);
        gFieldTalkTurning = 1;
    } else if (MsgBlocksPlay() == 0) {
        Actor *actor = gFieldTalkActor;

        if (actor != NULL) {
            actor->flags = (actor->flags & ~0x140) | 0x80;
            actor->heading = gFieldTalkHeading;
            actor->model->heading = (gFieldTalkHeading - 0x8000) & 0xFFFF;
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
        gFieldTalkTurning = ChrTalkApproach(gFieldTalkActor->model->position);
    }
}
