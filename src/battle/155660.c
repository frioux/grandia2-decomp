#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0;
    u32 frames;
} Motion;

typedef struct {
    s32 kind;
    u8 unk4[0x34];
    Motion *idle;
    u8 unk3C[0xC];
    Motion *cast;
    Motion *hold;
    u8 unk50[0x20];
    void *idleEvents;
    u8 unk74[0xC];
    void *castEvents;
    void *holdEvents;
} Data;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    s32 sound;
    void *events;
    void *nextEvents;
    f32 frame;
    u8 unk3C[4];
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 unk4C;
    s32 state;
    s32 step;
    s32 target;
    u8 unk5C[0x1C];
    s32 item;
    s32 rank;
    Vec3 position;
    Vec3 previous;
    u8 unk98[0x10];
    s32 angle;
    u8 unkAC[0x14];
    s32 unkC0;
    u8 unkC4[4];
    f32 wait;
    f32 rate;
    u8 unkD0[4];
    f32 unkD4;
    u8 unkD8[0x40];
    void *work;
    u8 unk11C[4];
    Data *data;
    u8 unk124[0x14];
    s32 maxPoints;
    s32 points;
    u8 unk140[0x80];
    s32 status;
    s32 levels[8];
    u8 unk1E4[0x70];
} Actor;

typedef struct {
    u8 unk0[2];
    u8 name[0x12];
    s16 cost;
    u8 unk16[1];
    s8 type;
    u8 unk18[6];
    s16 slow;
    s16 fast;
    s16 speed;
    s8 effect;
    u8 unk25[0xB];
    u8 flags;
    u8 unk31[0x3B];
} Move;

typedef struct {
    void *motion;
    void *events;
    s32 running;
} Work;

extern Actor btlUnits[];
extern Move *gPartyMoves;
extern s32 D_00164ACC;
extern f32 D_00166058[];
extern f32 D_00166148[];
extern void func_0011A2C8(Actor *, s32);
extern void func_0011A370(Actor *);
extern void func_0011A400(s32);
extern void func_0010C1B0(Actor *);
extern f32 func_0010C130(Actor *, s32, s32);
extern void func_00156010(Actor *);
extern void func_0015E388(s32, s32);
extern void VoicePlayStored(void);
extern void func_0015E058(void);
extern s32 KeyListFind(Actor *, s32, s32);
extern void EffectLoad(s32, Actor *, f32);
extern void MessageShow(u8 *, s32, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void *func_0010F410(s32);
extern void BattleFree(void *);

#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283184))

static inline void SetMotion(Actor *actor, Motion *motion, void *events, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->nextEvents = events;
    actor->events = events;
    actor->last = start;
    actor->frame = start;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

static inline void SetMotionSound(Actor *actor, Motion *motion, s32 sound, void *events, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->sound = sound;
    actor->nextEvents = events;
    actor->events = events;
    actor->last = start;
    actor->frame = start;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

void func_00155660(Actor *actor) {
    Data *data = actor->data;
    Work *work = actor->work;
    Actor *target = &btlUnits[actor->target];
    s32 old;
    f32 key;
    f32 penalty;
    s32 level;
    s32 kind;

    switch (actor->state) {
    case 0:
        if (D_00164ACC <= 0) {
            actor->previous = actor->position;
            func_0011A2C8(actor, 0x83);
            return;
        }
        if (actor->step == 0) {
            Move *move;

            kind = actor->item;
            move = &gPartyMoves[kind];
            if (kind < 5) {
                penalty = (5 - actor->levels[0]) * 0.08f;
            } else if (kind < 10) {
                penalty = (5 - actor->levels[1]) * 0.08f;
            } else if (kind < 16) {
                penalty = (5 - actor->levels[5]) * 0.08f;
            } else if (kind < 21) {
                penalty = (5 - actor->levels[2]) * 0.08f;
            } else if (kind < 25) {
                penalty = (5 - actor->levels[6]) * 0.08f;
            } else if (kind < 30) {
                penalty = (5 - actor->levels[3]) * 0.08f;
            } else if (kind < 36) {
                penalty = (5 - actor->levels[7]) * 0.08f;
            } else {
                penalty = (5 - actor->levels[4]) * 0.08f;
            }
            if (penalty < -0.39f && actor->rank >= 5) {
                actor->wait = 0.0f;
                actor->unkD4 = 1.0f;
            } else {
                if (penalty < 0.0f) {
                    penalty = 0.0f;
                }
                penalty += (5 - actor->rank) * 0.15f;
                actor->rate = 1.0f / ((move->slow - move->fast) * penalty + move->fast);
            }
            {
                Motion *motion = data->cast;
                void *events = data->castEvents;

                SetMotion(actor, motion, events, 0.0f);
            }
            func_0015E388(actor->index, 1);
            actor->step++;
        } else if (actor->frame == actor->last && actor->motion == data->cast) {
            {
                Motion *motion = data->hold;
                void *events = data->holdEvents;

                SetMotion(actor, motion, events, 0.0f);
            }
        }
        if (actor->wait <= 0.0f) {
            Move *move;

            move = &gPartyMoves[actor->item];
            actor->rate = 0.0f;
            actor->wait = 0.0f;
            if (actor->points < (s32)floorf(move->cost * D_00166058[actor->index] + 0.001f) || (actor->status & 0x20) ||
                ((move->flags & 0x80) && move->type == 1 && !(target->status & 0x80))) {
                actor->unkC0 = 1;
                actor->wait = move->speed * 0.0001f - D_00166148[actor->index];
                actor->previous = actor->position;
                func_0011A2C8(actor, 0x80);
                return;
            }
            func_0011A370(actor);
            MessageShow(gPartyMoves[actor->item].name, 0x12, 0xB4);
            SoundSetVolume(0x7E, 0xE0, 0xF5);
            func_0015E388(actor->index, 2);
            actor->points -= (s32)floorf(move->cost * D_00166058[actor->index] + 0.001f);
            if (actor->points < 0) {
                actor->points = 0;
            } else if (actor->points > actor->maxPoints) {
                actor->points = actor->maxPoints;
            }
            actor->step = 0;
            actor->state++;
        }
        break;
    case 1:
        func_0010C1B0(actor);
        if (actor->frame == actor->last && actor->motion == data->cast) {
            {
                Motion *motion = data->hold;
                void *events = data->holdEvents;

                SetMotion(actor, motion, events, 0.0f);
            }
        }
        break;
    case 2:
        switch (actor->step) {
        case 0:
            actor->work = func_0010F410(0xC);
            work = actor->work;
            work->running = 1;
            actor->step++;
        case 1:
            func_0010C1B0(actor);
            func_00156010(actor);
            if (actor->frame == actor->last && actor->motion == data->cast) {
                {
                    Motion *motion = data->hold;
                    void *events = data->holdEvents;

                    SetMotion(actor, motion, events, 0.0f);
                }
            }
            if (work->running == 0 && actor->motion == data->hold) {
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 3:
        if (actor->step == 0) {
            old = actor->events;
            actor->events = work->events;
            key = func_0010C130(actor, 3, 0);
            actor->events = old;
            EffectLoad(gPartyMoves[actor->item].effect, actor, key);
            actor->step++;
        }
        func_0010C1B0(actor);
        break;
    case 4:
        switch (actor->step) {
        case 0:
            if (actor->target != actor->index) {
                actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
            }
            VoicePlayStored();
            {
                Motion *motion = work->motion;
                void *events = work->events;

                SetMotionSound(actor, motion, 0, events, 0.0f);
            }
            actor->nextEvents = 0;
            actor->last = actor->end;
            actor->step++;
        case 1:
            if (KeyListFind(actor, 3, 0)) {
                func_0015E058();
                actor->step++;
            }
            break;
        }
        break;
    case 5:
        if (actor->step == 0) {
            func_0015E388(actor->index, 4);
            actor->step++;
        }
        break;
    case 6:
        BattleFree(work->motion);
        BattleFree(work->events);
        BattleFree(actor->work);
        {
            Motion *motion = data->idle;
            void *events = data->idleEvents;

            SetMotion(actor, motion, events, 0.0f);
        }
        actor->unkC0 = 1;
        actor->wait = gPartyMoves[actor->item].speed * 0.0001f - D_00166148[actor->index];
        actor->previous = actor->position;
        func_0011A2C8(actor, 0x80);
        func_0011A400(actor->index);
        SoundSetVolume(0x7E, 0xFF, 0xF5);
        break;
    }
}
