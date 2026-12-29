/* Running from a battle. */
#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s32 record;
    u8 unk4[0x38];
    Motion *charge;
    Motion *start;
    Motion *wait;
    u8 unk48[0x2C];
    void *chargeArg;
    void *startArg;
    void *waitArg;
} ActorData;

typedef struct {
    u8 unk0[0x20];
    f32 x;
    u8 unk24[0x4];
    f32 z;
} View;

extern Actor btlUnits[];
extern s32 btlEnemiesLeft;
extern s32 btlPhase;
extern s32 btlActingUnit;
extern s32 btlAbortStatus;
extern View btlCameraShot;
extern s32 btlEscapeVoices[];
extern u8 btlEscapeMessages[][0x28];
extern s32 BtlUnitTurnToTarget(Actor *);
extern void BtlSchedActStart(Actor *);
extern void CameraStart(s32, s32, Actor *, void (*)());
extern void SoundSetVolume(s32, s32, s32);
extern void MessageShow(u8 *, s32, s32);
extern void MessageClose(void);
extern void BtlUnitSetState(Actor *, s32);
extern void VoicePlayStream(s32);
extern void VoicePlayStored(void);
extern s32 BtlUnitMoveToward(Actor *, ActorVec *, s32, f32, f32);
extern void FxTraceStopAll(s32);
extern void IpGaugeSetShown(s32);
extern void BtlFadeStart(s32, s32, s32, s32);

void BtlCamProcHold(void);

void ActionPartyEscape(Actor *actor) {
    ActorData *data = ((ActorData *)actor->data);
    u8 status[4];
    s32 i;
    switch (actor->state) {
        case 0:
            if (btlEnemiesLeft <= 0) {
            actor->goal = actor->position;
            BtlUnitSetState(actor, 0x83);
        } else {
            if (actor->step == 0) {
                actor->rate = 0.0055555557f;
                SET_MOTION(actor, data->start, data->startArg, 0.0f);
                actor->step++;
            } else
                if ((actor->frame == actor->last) && (actor->motion == data->start)) {
                SET_MOTION(actor, data->wait, data->waitArg, 0.0f);
            }
            BtlUnitTurnToTarget(actor);
            if (actor->charge <= 0.0f) {
                actor->rate = 0.0f;
                actor->charge = 0.0f;
                BtlSchedActStart(actor);
                CameraStart(0, 0, actor, BtlCamProcHold);
                SoundSetVolume(0x7E, 0xE0, 0xE6);
                MessageShow(btlEscapeMessages[data->record], 0x28, 0xB4);
                btlPhase = 0x82;
                actor->state++;
                actor->step = 0;
            }
        }
            break;
        case 1:
            switch (actor->step) {
            case 0:
                VoicePlayStream(btlEscapeVoices[data->record - 1]);
                actor->time = 0;
                actor->step++;
            case 1:
                BtlUnitTurnToTarget(actor);
                ((s32 (*)(s32, s32 *)) (*((s32 *) 0x10222C)))(0x7D, status);
                if (((u32) (status[0] - 1)) < 2) {
                actor->step = 0;
                actor->state++;
            }
                break;
        }
            break;
        case 2:
            switch (actor->step) {
            case 0:
                VoicePlayStored();
                SET_MOTION(actor, data->charge, data->chargeArg, 0.0f);
                actor->time = 0;
                actor->goal.x = btlCameraShot.x;
                actor->step++;
                actor->goal.y = 0;
                actor->goal.z = btlCameraShot.z;
            case 1:
                BtlUnitMoveToward(actor, &actor->goal.x, 2, (actor->sheet.moveSpeed * 9.6f) * ((btlActingUnit == 0xC) ? (actor->sheet.paceScale) : (0.01f)), 10.0f);
                if (actor->time == 0x1E) {
                Actor *other = btlUnits;
                for (i = 3; i >= 0; i--) {
                    if ((other->life >= 0x40) && (other != actor)) {
                        BtlUnitSetState(other, 0x89);
                        other->speed = 0.5f;
                        other->flags |= 8;
                        other->fade = 1.0f;
                        other->nextEvents = 0;
                        other->events = 0;
                        FxTraceStopAll(other->index);
                    }
                    other++;
                }
                IpGaugeSetShown(0);
            } else
                if (actor->time == 0x3C) {
                BtlFadeStart(1, 0, 0xFF000000, 0x78);
            } else
                if (actor->time == 0xD2) {
                MessageClose();
            } else
                if (actor->time == 0xDC) {
                btlAbortStatus = 1;
            }
                break;
        }
            break;
    }
}

/* A party member runs to where the camera looks. */
void ActionPartyEscapeFollow(Actor *actor) {
    MemberData *data = actor->data;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            SET_MOTION(actor, data->motions[1], data->events[1], 0.0f);
            actor->time = 0;
            actor->goal.x = btlCameraShot.x;
            actor->goal.y = 0.0f;
            actor->goal.z = btlCameraShot.z;
            actor->step++;
        case 1:
            BtlUnitMoveToward(actor, &actor->goal, 2,
                actor->sheet.moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->sheet.paceScale : 0.01f), 10.0f);
            break;
        }
        break;
    }
}

void BtlCamProcHold(void) {
}
