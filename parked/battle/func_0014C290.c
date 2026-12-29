/* Parked: score 25. Creates and places the enemies; the shape's and the event list's registers are exchanged where the first motion is set. */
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
    Point enemies[8];
    Point party[4];
} Formation;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef struct Actor Actor;

typedef struct {
    s32 id;
    u8 unk4[4];
    void *unk8;
    void *unkC;
    u8 unk10[4];
    void (*setup)(Actor *actor, s32 command);
    u8 unk18[0x10];
    Motion *motion;
    u8 unk2C[0x10];
    void *sound;
    u8 unk40[0x10];
    void *motionFlags;
    u8 unk54[0x32];
    s16 weight;
    u8 unk88[0x1C];
    s16 speed;
    u8 unkA6[0x162];
} Record;

struct Actor {
    s32 index;
    u8 unk4[4];
    s32 unk8;
    f32 alpha;
    Vec3 unk10;
    f32 unk1C;
    void *unk20;
    void *unk24;
    Motion *motion;
    void *sound;
    void *unk34;
    void *unk30;
    f32 frame;
    f32 unk3C;
    f32 last;
    f32 end;
    s32 kind;
    u8 unk4C[4];
    void *state;
    s32 step;
    u8 unk58[8];
    s32 flags;
    s32 unk64;
    u8 unk68[4];
    s32 timer;
    f32 speed;
    s32 unk74;
    u8 unk78[8];
    Vec3 goal;
    Vec3 position;
    u8 unk98[0xC];
    s32 unkA4;
    s32 unkA8;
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
    u8 unk124[0x130];
};

typedef struct {
    u8 unk0[8];
    s32 rank;
    u8 unkC[8];
    u8 ids[8];
} Encounter;

extern Encounter btlStageSetup;
extern Actor btlEnemyUnits[];
extern Record btlEnemies[];
extern s32 btlEnemiesLeft;
extern s32 btlEnemyCountAtStart;
extern s32 btlUnitCallbacks[];
extern s32 gSpecialBattle;
extern void ActorLoadEnemyStats(Actor *actor, Record *record);

/* Creates the enemies of an encounter, places them and orders their turns. */
void BtlEnemiesCreate(Formation *formation) {
    s32 order[8];
    f32 weight[8];
    f32 *chance;
    s32 *next;
    f32 base;
    Actor *unit;
    s32 turn;
    s32 place;
    s32 slot;
    s32 j;
    s32 count;
    s32 total;

    count = 0;
    for (slot = 0; slot < 8; slot++) {
        if (btlStageSetup.ids[slot]) {
            Actor *actor = &btlEnemyUnits[count];
            Record *record;

            record = btlEnemies;
            for (j = 0; j < 8; j++, record++) {
                if (record->id == btlStageSetup.ids[slot]) {
                    break;
                }
            }
            if (j >= 8) {
                break;
            }
            actor->unk8 = 5;
            actor->data = &btlEnemies[j];
            {
                Motion *motion = record->motion;
                void *flags = record->motionFlags;
                void *sound = record->sound;
                void *a = record->unk8;
                void *b = record->unkC;
                u32 frames = motion->frames;

                actor->unk20 = a;
                actor->unk24 = b;
                actor->sound = sound;
                actor->unk30 = flags;
                actor->unk34 = flags;
                actor->motion = motion;
                actor->frame = actor->last = 0.0f;
                actor->end = (f32)frames - 1.0f;
            }
            actor->unk3C = 0.5f;
            actor->frame = 0.0f;
            actor->last = 0.0f;
            actor->end = 0.0f;
            actor->kind = 0x80;
            actor->step = 0;
            actor->state = 0;
            actor->unk100 = 0;
            actor->unk104 = 0;
            record->setup(actor, 0x80);
            actor->speed = record->speed;
            actor->unkEC = 0;
            actor->state = (void *)1;
            btlUnitCallbacks[actor->index] = 0;
            actor->unkF0 = 0;
            actor->unkF4 = 0;
            actor->unkF8 = 0;
            actor->unkFC = 0;
            actor->unkDC = 0x80;
            actor->unkE0 = 0;
            actor->unkAC = 0;
            actor->unkA4 = 0;
            actor->unkA8 = 0;
            actor->unkB0 = 0;
            actor->unkB4 = actor->unkB8 = actor->unkBC = 1.0f;
            actor->unk10.x = actor->unk10.y = actor->unk10.z = actor->unk1C = 0.0f;
            actor->alpha = 1.0f;
            actor->charge = 0;
            actor->unkD0 = 0.0f;
            actor->unkD4 = 1.0f;
            actor->unkD8 = 0;
            actor->flags = 0;
            actor->unk64 = 0;
            actor->timer = 0;
            actor->unk74 = 5;
            ActorLoadEnemyStats(actor, record);
            count++;
        }
    }
    btlEnemyCountAtStart = count;
    btlEnemiesLeft = count;
    if (gSpecialBattle) {
        Actor *actor;

        for (place = 0, actor = btlEnemyUnits; place < btlEnemiesLeft; place++, actor++) {
            actor->position.x = actor->goal.x = formation->enemies[place].x;
            actor->position.y = actor->goal.y = 0.0f;
            actor->position.z = actor->goal.z = formation->enemies[place].z;
        }
    } else {
        Actor *actor;
        s32 j;

        for (place = 0; place < btlEnemiesLeft; place++) {
            order[place] = place;
        }
        for (place = 0; place < btlEnemiesLeft; place++) {
            for (j = place + 1; j < btlEnemiesLeft; j++) {
                if (syRand() * (1.0f / 32768.0f) < 0.5f) {
                    s32 swap = order[place];

                    order[place] = order[j];
                    order[j] = swap;
                }
            }
        }
        for (place = 0, actor = btlEnemyUnits; place < btlEnemiesLeft; place++, actor++) {
            actor->position.x = actor->goal.x = formation->enemies[order[place]].x;
            actor->position.y = actor->goal.y = 0.0f;
            actor->position.z = actor->goal.z = formation->enemies[order[place]].z;
        }
    }
    total = 0;
    next = order;
    for (turn = 0, unit = btlEnemyUnits; turn < btlEnemiesLeft; turn++, unit++) {
        total += unit->data->weight;
        *next++ = turn;
    }
    for (turn = 0, unit = btlEnemyUnits, chance = weight; turn < btlEnemiesLeft; turn++, unit++, chance++) {
        *chance = (f32)unit->data->weight / (f32)total * (syRand() * (1.0f / 32768.0f));
    }
    {
        s32 j;

        for (turn = 0; turn < btlEnemiesLeft - 1; turn++) {
            for (j = turn + 1; j < btlEnemiesLeft; j++) {
                if (weight[order[turn]] < weight[order[j]]) {
                    s32 first = order[turn];

                    order[turn] = order[j];
                    order[j] = first;
                }
            }
        }
    }
    switch (btlStageSetup.rank) {
    case 0:
        base = 0.3f;
        break;
    case 1:
        base = 0.5f;
        break;
    case 2:
        base = 0.1f;
        break;
    }
    for (turn = 0; turn < btlEnemiesLeft; turn++) {
        unit = &btlEnemyUnits[order[turn]];
        unit->unkC8 = 0.5f / btlEnemiesLeft * turn + base;
        unit->unkC4 = 200.0f - unit->unkC8 * 200.0f;
    }
}
