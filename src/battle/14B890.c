#include "common.h"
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
} Motion;

typedef struct Actor Actor;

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
    Motion *motion;
    u8 unk3C[0x34];
    s32 motionFlags;
    u8 unk74[0x6C];
} Record;

struct Actor {
    s32 index;
    s32 unk4;
    s32 unk8;
    f32 alpha;
    Vec3 unk10;
    f32 unk1C;
    s32 unk20;
    u8 *unk24;
    Motion *motion;
    s32 sound;
    s32 unk34;
    s32 unk30;
    f32 frame;
    f32 unk3C;
    f32 last;
    f32 end;
    s32 kind;
    s32 unk4C;
    s32 state;
    s32 step;
    u8 unk58[8];
    s32 flags;
    s32 unk64;
    u8 unk68[4];
    s32 timer;
    u8 unk70[0x10];
    Vec3 goal;
    Vec3 position;
    u8 unk98[0xC];
    s32 unkA4;
    s32 angle;
    s32 unkAC;
    s32 unkB0;
    f32 unkB4;
    f32 unkB8;
    f32 unkBC;
    s32 charge;
    f32 unkC4;
    f32 unkC8;
    u8 unkCC[4];
    f32 unkD0;
    f32 unkD4;
    s32 unkD8;
    s32 unkDC;
    s32 unkE0;
    u8 unkE4[8];
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    s32 unk104;
    u8 unk108[0x18];
    Record *data;
    u8 unk124[0x10];
    s32 unk134;
    u8 unk138[0x88];
    s32 unk1C0;
    u8 unk1C4[0x90];
};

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
            actor->kind = 0;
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
                actor->unk8 = 5;
                actor->data = &btlParty[j];
                PartySheetInit(actor, record);
                {
                    Motion *motion = record->motion;
                    s32 flags = record->motionFlags;
                    u8 *sound = record->sound;
                    s32 a = record->unk8;
                    u32 frames = motion->frames;

                    actor->unk20 = a;
                    actor->unk24 = sound;
                    actor->unk30 = flags;
                    actor->unk34 = flags;
                    actor->motion = motion;
                    actor->frame = actor->last = 0.0f;
                    actor->end = (f32)frames - 1.0f;
                }
                actor->unk3C = 0.5f;
                actor->sound = 0;
                actor->frame = 0.0f;
                actor->last = 0.0f;
                actor->end = 0.0f;
                actor->kind = 0x80;
                actor->step = 0;
                actor->state = 0;
                actor->unk100 = 0;
                actor->unk104 = 0;
                record->setup(actor, 0x80);
                actor->state = 1;
                actor->unkEC = 0;
                btlUnitCallbacks[actor->index] = 0;
                actor->unkF0 = 0;
                actor->unkF4 = 0;
                actor->unkF8 = 0;
                actor->unkFC = 0;
                actor->unkDC = 0x80;
                actor->unkE0 = 0;
                actor->unkAC = 0;
                actor->unkA4 = 0;
                actor->angle = 0;
                actor->unkB0 = 0;
                actor->unkB4 = actor->unkB8 = actor->unkBC = 1.0f;
                actor->unk10.x = actor->unk10.y = actor->unk10.z = actor->unk1C = 0.0f;
                actor->alpha = 1.0f;
                actor->charge = 0;
                actor->unkD0 = 0.0f;
                actor->unkD4 = 1.0f;
                actor->unkD8 = 0;
                actor->unk4C = 0;
                actor->flags = 0;
                actor->unk64 = 0;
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
            if (actor->kind > 0 && actor->unk134 <= 0) {
                actor->unk134 = 0;
                actor->unk1C0 = 0x80;
                actor->kind = 2;
                actor->step = 0;
                actor->state = 0;
                actor->unk100 = 0;
                actor->unk104 = 0;
                actor->data->setup(actor, 2);
                actor->state = 2;
                actor->unkC8 = 1.0f;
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
            actor->position.x = actor->goal.x = formation->party[order[place]].x;
            actor->position.y = actor->goal.y = 0.0f;
            actor->position.z = actor->goal.z = formation->party[order[place]].z;
        }
    }
    total = 0;
    for (turn = 0, unit = btlUnits; turn < btlPartyLeft; unit++) {
        if (unit->kind >= 0x40) {
            total += unit->data->stats->weight;
            order[turn++] = unit->index;
        }
    }
    for (turn = 0; turn < btlPartyLeft; turn++) {
        unit = &btlUnits[order[turn]];
        weight[turn] = (f32)unit->data->stats->weight / (f32)total * (syRand() * (1.0f / 32768.0f));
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
        unit->unkC8 = (turn + 0.5f) * 0.25f;
        unit->unkC4 = 200.0f - unit->unkC8 * 200.0f;
    }
}
