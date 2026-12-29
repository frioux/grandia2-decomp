#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 z;
} Point;

typedef struct {
    s32 unk0;
    u32 frames;
} LocalMotion;

typedef struct {
    u8 unk0[0x2C];
    s16 weight;
} Stats;

typedef struct {
    s32 id;
    u8 unk4[4];
    s32 unk8;
    u8 unkC[4];
    Stats *stats;
    void (*setup)(Actor *actor, s32 command);
    u8 unk18[8];
    u8 sound[0x18];
    LocalMotion *motion;
    u8 unk3C[0x34];
    s32 motionFlags;
    u8 unk74[0x6C];
} Record;

typedef struct {
    Point enemies[8];
    Point party[4];
} Formation;

typedef struct {
    u8 unk0[0x10];
    u8 party[4];
} Encounter;

extern Encounter btlStageSetup;
extern Actor btlUnits[];
extern Record btlParty[];
extern s32 btlPartyLeft;
extern s32 btlPartyCountAtStart;
extern s32 btlUnitHeldItem[];
extern s32 btlUnitCallbacks[];
extern void PartySheetInit(Actor *actor, Record *record);
extern void ActorLoadStats(Actor *actor, Record *record);

/* Creates the party's combatants, places them and orders their turns. */
void BtlPartyCreate(Formation *formation) {
    s32 order[4];
    f32 weight[4];
    Actor *unit;
    s32 turn;
    s32 place;
    s32 slot;
    s32 count;
    s32 total;

    {
        Actor *actor;

        for (slot = 0, actor = btlUnits; slot < 12; slot++, actor++) {
            actor->index = slot;
            actor->life = 0;
            actor->unk4 = 0;
        }
    }
    count = 0;
    {
        s32 j;

        for (slot = 0; slot < 4; slot++) {
            if (btlStageSetup.party[slot]) {
                Actor *actor = &btlUnits[count];
                Record *record = btlParty;

                for (j = 0; j < 4; j++, record++) {
                    if (record->id == btlStageSetup.party[slot]) {
                        break;
                    }
                }
                if (j >= 4) {
                    continue;
                }
                actor->visible = 5;
                ((Record *)actor->data) = &btlParty[j];
                PartySheetInit(actor, record);
                {
                    LocalMotion *motion = record->motion;
                    s32 flags = record->motionFlags;
                    u8 *sound = record->sound;
                    s32 a = record->unk8;
                    u32 frames = motion->frames;

                    actor->keys = a;
                    ((u8 *)actor->texture) = sound;
                    actor->nextEvents = flags;
                    actor->events = flags;
                    actor->motion = motion;
                    actor->frame = actor->last = 0.0f;
                    actor->end = (f32)frames - 1.0f;
                }
                actor->speed = 0.5f;
                actor->shape = 0;
                actor->frame = 0.0f;
                actor->last = 0.0f;
                actor->end = 0.0f;
                actor->life = 0x80;
                actor->step = 0;
                actor->state = 0;
                actor->unk100 = 0;
                actor->draw = 0;
                record->setup(actor, 0x80);
                actor->state = 1;
                actor->unkEC = 0;
                btlUnitCallbacks[actor->index] = 0;
                actor->unkF0 = 0;
                actor->unkF4 = 0;
                actor->unkF8 = 0;
                actor->unkFC = 0;
                actor->queued = 0x80;
                actor->nextStep = 0;
                actor->unkAC = 0;
                actor->unkA4 = 0;
                actor->angle = 0;
                actor->turning = 0;
                actor->scale[0] = actor->scale[1] = actor->scale[2] = 1.0f;
                actor->offset.x = actor->offset.y = actor->offset.z = actor->unk1C = 0.0f;
                actor->fade = 1.0f;
                actor->unkC0 = 0;
                actor->unkD0 = 0.0f;
                actor->unkD4 = 1.0f;
                actor->halted = 0;
                actor->time = 0;
                actor->flags = 0;
                actor->options = 0;
                actor->timer = 0;
                ActorLoadStats(actor, record);
                count++;
            }
            btlUnitHeldItem[slot] = 0;
        }
    }
    btlPartyCountAtStart = count;
    btlPartyLeft = count;
    {
        Actor *actor;
        s32 i;

        for (i = 0, actor = btlUnits; i < 4; i++, actor++) {
            if (actor->life > 0 && actor->health <= 0) {
                actor->health = 0;
                actor->status = 0x80;
                actor->life = 2;
                actor->step = 0;
                actor->state = 0;
                actor->unk100 = 0;
                actor->draw = 0;
                ((Record *)((Record *)actor->data))->setup(actor, 2);
                actor->state = 2;
                actor->charge = 1.0f;
                actor->angle = (s32)(syRand() * (1.0f / 32768.0f) * 65536.0f);
                btlPartyLeft--;
            }
        }
    }
    for (place = 0; place < btlPartyCountAtStart; place++) {
        order[place] = place;
    }
    {
        s32 j;

        for (place = 0; place < btlPartyCountAtStart; place++) {
            for (j = place + 1; j < btlPartyLeft; j++) {
                if (syRand() * (1.0f / 32768.0f) < 0.5f) {
                    s32 swap = order[place];

                    order[place] = order[j];
                    order[j] = swap;
                }
            }
        }
    }
    {
        Actor *actor;

        for (place = 0, actor = btlUnits; place < btlPartyCountAtStart; place++, actor++) {
            actor->goal.x = actor->position.x = formation->party[order[place]].x;
            actor->goal.y = actor->position.y = 0.0f;
            actor->goal.z = actor->position.z = formation->party[order[place]].z;
        }
    }
    total = 0;
    for (turn = 0, unit = btlUnits; turn < btlPartyLeft; unit++) {
        if (unit->life >= 0x40) {
            total += ((Record *)((Record *)unit->data))->stats->weight;
            order[turn++] = unit->index;
        }
    }
    for (turn = 0; turn < btlPartyLeft; turn++) {
        unit = &btlUnits[order[turn]];
        weight[turn] = (f32)((Record *)((Record *)unit->data))->stats->weight / (f32)total * (syRand() * (1.0f / 32768.0f));
    }
    {
        s32 j;

        for (turn = 0; turn < btlPartyLeft - 1; turn++) {
            for (j = turn + 1; j < btlPartyLeft; j++) {
                if (weight[order[turn]] < weight[order[j]]) {
                    s32 first = order[turn];

                    order[turn] = order[j];
                    order[j] = first;
                }
            }
        }
    }
    for (turn = 0; turn < btlPartyLeft; turn++) {
        unit = &btlUnits[order[turn]];
        unit->charge = (turn + 0.5f) * 0.25f;
        unit->unkC4 = 200.0f - unit->charge * 200.0f;
    }
}
