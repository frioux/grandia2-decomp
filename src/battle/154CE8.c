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
    u8 unk3C[4];
    Motion *cast;
    Motion *hold;
    u8 unk48[0x28];
    void *idleEvents;
    u8 unk74[4];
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
    u8 unk7C[4];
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
    u8 unk124[0x9C];
    s32 status;
    u8 unk1C4[0x20];
    s32 level;
    u8 unk1E8[0x6C];
} Actor;

typedef struct {
    u8 unk0[1];
    s8 type;
    u8 unk2[4];
    s16 slow;
    s16 fast;
    s8 unkA;
    u8 unkB[0xB];
    s8 flags;
    u8 unk17[5];
    s8 keep;
} Skill;

typedef struct {
    u8 name[0x48];
    s32 skill;
    u8 unk4C[4];
} Item;

typedef struct {
    u8 unk0[0x1C];
    s16 speed;
    u8 unk1E[0x32];
} Creature;

typedef struct {
    void *motion;
    void *events;
    s32 running;
} Work;

typedef struct {
    u8 unk0[0x24];
    s8 counts[0x400];
} Save;

extern Actor btlUnits[];
extern Item *gItems;
extern Creature *D_00161B00;
extern Save btlOptions;
extern s32 D_00164ACC;
extern s32 D_00164AD8[];
extern f32 D_00166168[];
extern void func_0011A2C8(Actor *, s32);
extern void func_0011A370(Actor *);
extern void func_0011A400(s32);
extern void func_0010C1B0(Actor *);
extern f32 func_0010C130(Actor *, s32, s32);
extern void func_001555C8(Actor *);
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

static inline void Return(Actor *actor, Data *data) {
    actor->unkC0 = 1;
    actor->wait = D_00161B00[data->kind - 1].speed * 0.0001f - D_00166168[actor->index];
    actor->previous = actor->position;
    func_0011A2C8(actor, 0x80);
}

void func_00154CE8(Actor *actor) {
    Data *data = actor->data;
    Work *work = actor->work;
    Actor *target = &btlUnits[actor->target];
    void *old;
    f32 key;

    switch (actor->state) {
    case 0:
        if (D_00164ACC <= 0) {
            actor->previous = actor->position;
            func_0011A2C8(actor, 0x83);
            return;
        }
        if (actor->step == 0) {
            Skill *skill = (Skill *)((u8 *)gItems + gItems[actor->item].skill);
            if (actor->level >= 10) {
                actor->wait = 0.0f;
                actor->unkD4 = 1.0f;
            } else if (actor->level >= 5) {
                actor->rate = 1.0f / skill->fast;
            } else {
                actor->rate = 1.0f / ((skill->slow - skill->fast) * ((5 - actor->level) * 0.2f) + skill->fast);
            }
            {
                Motion *motion = data->cast;
                void *events = data->castEvents;

                SetMotion(actor, motion, events, 0.0f);
            }
            actor->step++;
        } else if (actor->frame == actor->last && actor->motion == data->cast) {
            {
                Motion *motion = data->hold;
                void *events = data->holdEvents;

                SetMotion(actor, motion, events, 0.0f);
            }
        }
        func_0010C1B0(actor);
        if (actor->wait <= 0.0f) {
            actor->rate = 0.0f;
            actor->wait = 0.0f;
            {
                Skill *skill = (Skill *)((u8 *)gItems + gItems[actor->item].skill);
                if ((skill->flags & 0x80) && skill->type == 1 && !(target->status & 0x80)) {
                    btlOptions.counts[actor->item]++;
                    D_00164AD8[actor->index] = 0;
                    {
                        Motion *motion = data->idle;
                        void *events = data->idleEvents;

                        SetMotion(actor, motion, events, 0.0f);
                    }
                    actor->unkC0 = 1;
                    actor->wait = D_00161B00[data->kind - 1].speed * 0.0001f - D_00166168[actor->index];
                    actor->previous = actor->position;
                    func_0011A2C8(actor, 0x80);
                    return;
                }
                func_0011A370(actor);
                MessageShow(gItems[actor->item].name, 0x12, 0xB4);
                SoundSetVolume(0x7E, 0xE0, 0xF5);
                actor->step = 0;
                actor->state++;
            }
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            actor->unk4C = 0;
            actor->work = func_0010F410(0xC);
            work = actor->work;
            work->running = 1;
            actor->step++;
        case 1:
            func_0010C1B0(actor);
            func_001555C8(actor);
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
    case 2:
        if (actor->step == 0) {
            old = actor->events;
            actor->events = work->events;
            key = func_0010C130(actor, 3, 0);
            actor->events = old;
            EffectLoad(((Skill *)((u8 *)gItems + gItems[actor->item].skill))->unkA, actor, key);
            actor->step++;
        }
        func_0010C1B0(actor);
        break;
    case 3:
        switch (actor->step) {
        case 0:
            if (actor->target != actor->index) {
                actor->angle = ANGLE(target->position.x - actor->position.x, target->position.z - actor->position.z);
            }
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
    case 4:
        break;
    case 5:
        BattleFree(work->motion);
        BattleFree(work->events);
        BattleFree(actor->work);
        if (D_00164AD8[actor->index] > 0) {
            Skill *skill = (Skill *)((u8 *)gItems + gItems[actor->item].skill);
            if (skill->keep < 100) {
                if (syRand() * (1.0f / 32768.0f) >= skill->keep * 0.01f) {
                    btlOptions.counts[actor->item]++;
                }
            }
            D_00164AD8[actor->index] = 0;
        }
        {
            Motion *motion = data->idle;
            void *events = data->idleEvents;

            SetMotion(actor, motion, events, 0.0f);
        }
        actor->unkC0 = 1;
        actor->wait = D_00161B00[data->kind - 1].speed * 0.0001f - D_00166168[actor->index];
        actor->previous = actor->position;
        func_0011A2C8(actor, 0x80);
        func_0011A400(actor->index);
        SoundSetVolume(0x7E, 0xFF, 0xF5);
        break;
    }
}
