#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct  {
    s32 record;
    u8 unk4[0x38];
    Motion *charge;
    Motion *start;
    Motion *wait;
    u8 unk48[0x2C];
    s32 chargeArg;
    s32 startArg;
    s32 waitArg;
} ActorData;
typedef struct  {
    s32 index;
    u8 unk4[8];
    f32 alpha;
    u8 unk10[0x18];
    Motion *motion;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    s32 state;
    s32 timer;
    s32 step;
    s32 sub;
    u8 unk58[8];
    s32 flags;
    u8 unk64[0x1C];
    Vec position;
    Vec goal;
    u8 unk98[0x30];
    f32 charge;
    f32 rate;
    u8 unkD0[0x50];
    ActorData *data;
    u8 unk124[0x38];
    s32 speedStat;
    u8 unk160[0xEC];
    f32 scale;
    u8 unk250[4];
} Actor;
typedef struct  {
    u8 unk0[0x20];
    f32 x;
    u8 unk24[4];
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
extern void BtlUnitTurnToTarget(Actor *);
extern void BtlSchedActStart(Actor *);
extern void CameraStart(s32, s32, Actor *, void (*)());
extern void BtlCamProcHold(void);
extern void SoundSetVolume(s32, s32, s32);
extern void MessageShow(u8 *, s32, s32);
extern void MessageClose(void);
extern void BtlUnitSetState(Actor *, s32);
extern void VoicePlayStream(s32);
extern void VoicePlayStored(void);
extern void BtlUnitMoveToward(Actor *, f32 *, s32, f32, f32);
extern void FxTraceStopAll(s32);
extern void IpGaugeSetShown(s32);
extern void BtlFadeStart(s32, s32, s32, s32);

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames = motion->frames;
    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->unk34 = flags;
    actor->last = start;
    actor->unk30 = flags;
    actor->frame = start;
    actor->motion = motion;
    actor->end = ((f32) frames) - 1.0f;
}

void ActionPartyEscape(Actor *actor) {
    ActorData *data = actor->data;
    u8 status[4];
    s32 i;
    switch (actor->step) {
        case 0:
            if (btlEnemiesLeft <= 0) {
            actor->goal = actor->position;
            BtlUnitSetState(actor, 0x83);
        } else {
            if (actor->sub == 0) {
                actor->rate = 0.0055555557f;
                {
                    Motion *m = data->start;
                    s32 flags = data->startArg;

                    SetMotion(actor, m, flags, 0.0f);
                }
                actor->sub++;
            } else
                if ((actor->frame == actor->last) && (actor->motion == data->start)) {
                {
                    Motion *m = data->wait;
                    s32 flags = data->waitArg;

                    SetMotion(actor, m, flags, 0.0f);
                }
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
                actor->step++;
                actor->sub = 0;
            }
        }
            break;
        case 1:
            switch (actor->sub) {
            case 0:
                VoicePlayStream(btlEscapeVoices[data->record - 1]);
                actor->timer = 0;
                actor->sub++;
            case 1:
                BtlUnitTurnToTarget(actor);
                ((s32 (*)(s32, s32 *)) (*((s32 *) 0x10222C)))(0x7D, status);
                if (((u32) (status[0] - 1)) < 2) {
                actor->sub = 0;
                actor->step++;
            }
                break;
        }
            break;
        case 2:
            switch (actor->sub) {
            case 0:
                VoicePlayStored();
                SetMotion(actor, data->charge, data->chargeArg, 0.0f);
                actor->timer = 0;
                actor->goal.x = btlCameraShot.x;
                actor->sub++;
                actor->goal.y = 0;
                actor->goal.z = btlCameraShot.z;
            case 1:
                BtlUnitMoveToward(actor, &actor->goal.x, 2, (actor->speedStat * 9.6f) * ((btlActingUnit == 0xC) ? (actor->scale) : (0.01f)), 10.0f);
                if (actor->timer == 0x1E) {
                Actor *other = btlUnits;
                for (i = 3; i >= 0; i--) {
                    if ((other->state >= 0x40) && (other != actor)) {
                        BtlUnitSetState(other, 0x89);
                        other->speed = 0.5f;
                        other->flags |= 8;
                        other->alpha = 1.0f;
                        other->unk34 = 0;
                        other->unk30 = 0;
                        FxTraceStopAll(other->index);
                    }
                    other++;
                }
                IpGaugeSetShown(0);
            } else
                if (actor->timer == 0x3C) {
                BtlFadeStart(1, 0, 0xFF000000, 0x78);
            } else
                if (actor->timer == 0xD2) {
                MessageClose();
            } else
                if (actor->timer == 0xDC) {
                btlAbortStatus = 1;
            }
                break;
        }
            break;
    }
}
