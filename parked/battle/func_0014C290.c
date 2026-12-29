/* Parked: score 8441. Creates and places the enemies; loop registers and the order of the loads differ. */
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 z;
    f32 x;
} Point;

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;

typedef struct Actor Actor;

typedef struct {
    s32 id;
    u8 unk4[4];
    s32 unk8;
    s32 unkC;
    u8 unk10[4];
    void (*setup)(Actor *actor, s32 command);
    u8 unk18[0x10];
    Motion *motion;
    u8 unk2C[0x10];
    s32 sound;
    u8 unk40[0x10];
    s32 motionFlags;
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
    s32 unk20;
    Motion *motion;
    s32 unk24;
    s32 sound;
    s32 unk34;
    s32 unk30;
    f32 frame;
    f32 unk3C;
    f32 last;
    f32 end;
    s32 kind;
    u8 unk4C[4];
    s32 state;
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


static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->unk34 = flags;
    actor->last = start;
    actor->frame = start;
    actor->unk30 = flags;
    actor->motion = motion;
    actor->end = (f32)frames - 1.0f;
}

/* Creates the enemies of an encounter, places them and orders their turns. */
void BtlEnemiesCreate(Point *places) {
    s32 order[8];
    f32 weight[8];
    f32 base;
    s32 i;
    s32 i_n9;
    s32 i_n8;
    s32 i_n6;
    s32 i_n2;
    s32 j;
    s32 j_n10;
    s32 j_n5;
    s32 count;
    s32 total;

    count = 0;
    for (i = 0; i < 8; i++) {
        if (btlStageSetup.ids[i]) {
            Actor *actor = &btlEnemyUnits[count];
            Record *record;

            record = btlEnemies;
            for (j = 0; j < 8; j++, record++) {
                if (record->id == btlStageSetup.ids[i]) {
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
                s32 flags = record->motionFlags;
                s32 sound = record->sound;
                s32 a = record->unk8;
                s32 b = record->unkC;
                u32 frames = motion->frames;

                actor->unk20 = a;
                actor->unk30 = flags;
                actor->motion = motion;
                actor->sound = sound;
                actor->unk24 = b;
                actor->unk34 = flags;
                actor->end = (f32)frames - 1.0f;
                actor->last = 0.0f;
                actor->frame = 0.0f;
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
            actor->state = 1;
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
        for (i_n2 = 0; i_n2 < count; i_n2++) {
            Actor *actor = &btlEnemyUnits[i_n2];

            actor->position.y = actor->goal.y = 0.0f;
            actor->goal.x = actor->position.x = places[i_n2].x;
            actor->position.z = actor->goal.z = places[i_n2].z;
        }
    } else {
        for (i = 0; i < count; i++) {
            order[i] = i;
        }
        for (i = 0; i < btlEnemiesLeft; i++) {
            for (j_n5 = i + 1; j_n5 < btlEnemiesLeft; j_n5++) {
                if (syRand() * (1.0f / 32768.0f) < 0.5f) {
                    s32 swap = order[j_n5];

                    order[j_n5] = order[i];
                    order[i] = swap;
                }
            }
        }
        for (i_n6 = 0; i_n6 < btlEnemiesLeft; i_n6++) {
            Actor *actor = &btlEnemyUnits[i_n6];

            actor->position.x = actor->goal.x = places[order[i_n6]].x;
            actor->position.y = actor->goal.y = 0.0f;
            actor->position.z = actor->goal.z = places[order[i_n6]].z;
        }
    }
    total = 0;
    for (i = 0; i < btlEnemiesLeft; i++) {
        total += btlEnemyUnits[i].data->weight;
        order[i] = i;
    }
    for (i_n8 = 0; i_n8 < btlEnemiesLeft; i_n8++) {
        weight[i_n8] = (f32)btlEnemyUnits[i_n8].data->weight / (f32)total * (syRand() * (1.0f / 32768.0f));
    }
    for (i_n9 = 0; i_n9 < btlEnemiesLeft - 1; i_n9++) {
        for (j_n10 = i_n9 + 1; j_n10 < btlEnemiesLeft; j_n10++) {
            if (weight[order[i_n9]] < weight[order[j_n10]]) {
                s32 first = order[i_n9];
                s32 second = order[j_n10];

                order[i_n9] = second;
                order[j_n10] = first;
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
    for (i = 0; i < btlEnemiesLeft; i++) {
        Actor *actor = &btlEnemyUnits[order[i]];

        actor->unkC8 = 0.5f / btlEnemiesLeft * i + base;
        actor->unkC4 = 200.0f - actor->unkC8 * 200.0f;
    }
}
