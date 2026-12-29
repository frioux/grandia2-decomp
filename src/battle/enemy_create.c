/* Creating a battle's enemies and putting every unit on its mark. */
#include "common.h"
#include "slots.h"
#include "btl_actor.h"

#define DISTANCE(a, b) ((*(f32(**)(ActorVec *, ActorVec *))njDistanceP2PSlot)(&(a)->position, &(b)->position))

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
} EnemyMotion;

typedef struct NewEnemy NewEnemy;

typedef struct {
    s32 id;
    u8 unk4[0x4];
    void *unk8;
    void *unkC;
    u8 unk10[4];
    void (*setup)(NewEnemy *actor, s32 command);
    u8 unk18[0x10];
    EnemyMotion *motion;
    u8 unk2C[0x10];
    EnemyMotion *shape;
    u8 unk40[0x10];
    EnemyMotion *motionFlags;
    u8 unk54[0x32];
    s16 weight;
    u8 unk88[0x1C];
    s16 speed;
    u8 unkA6[0x162];
} EnemyRecord;

/* the part of Actor this sets, with the types this function needs */
struct NewEnemy {
    s32 index;
    u8 unk4[4];
    s32 visible;
    f32 fade;
    Vec3 unk10;
    f32 unk1C;
    void *keys;
    void *texture;
    EnemyMotion *motion;
    EnemyMotion *shape;
    EnemyMotion *events;
    EnemyMotion *nextEvents;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    s32 life;
    u8 unk4C[4];
    void *state;
    s32 step;
    u8 unk58[8];
    s32 flags;
    s32 options;
    u8 unk68[4];
    s32 timer;
    f32 radius;
    s32 skill;
    u8 unk78[8];
    Vec3 position;
    Vec3 goal;
    u8 unk98[0xC];
    s32 unkA4;
    s32 angle;
    s32 unkAC;
    s32 unkB0;
    f32 unkB4;
    f32 unkB8;
    f32 unkBC;
    s32 unkC0;
    f32 unkC4;
    f32 charge;
    u8 unkCC[4];
    f32 unkD0;
    f32 unkD4;
    s32 halted;
    s32 queued;
    s32 unkE0;
    u8 unkE4[8];
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    s32 draw;
    u8 unk108[0x18];
    EnemyRecord *data;
    u8 unk124[0x130];
};

typedef struct {
    u8 unk0[0x8];
    s32 rank;
    u8 unkC[8];
    u8 ids[8];
} Encounter;

typedef struct Part {
    u8 unk0[0x8];
    f32 x;
    f32 y;
    f32 z;
    u8 unk14[0x18];
    struct Part *child;
    struct Part *next;
} Part;

typedef struct {
    u8 unk0[0x2C];
    Part *model;
} Owner;

extern Encounter btlStageSetup;
extern Actor btlEnemyUnits[];
extern EnemyRecord btlEnemies[];
extern s32 btlEnemiesLeft;
extern s32 btlEnemyCountAtStart;
extern s32 btlUnitCallbacks[];
extern s32 gSpecialBattle;
extern void ActorLoadEnemyStats(NewEnemy *actor, EnemyRecord *record);
extern Actor btlUnits[];
extern void BtlPartyCreate(Point *points);

/* Creates the enemies of an encounter, places them and orders their turns. */
void BtlEnemiesCreate(Formation *formation) {
    s32 order[8];
    f32 weight[8];
    f32 *chance;
    s32 *next;
    f32 base;
    NewEnemy *unit;
    s32 turn;
    s32 place;
    s32 slot;
    s32 j;
    s32 count;
    s32 total;

    count = 0;
    for (slot = 0; slot < 8; slot++) {
        if (btlStageSetup.ids[slot]) {
            NewEnemy *actor = &((NewEnemy *)btlEnemyUnits)[count];
            EnemyRecord *record;

            record = btlEnemies;
            for (j = 0; j < 8; j++, record++) {
                if (record->id == btlStageSetup.ids[slot]) {
                    break;
                }
            }
            if (j >= 8) {
                break;
            }
            actor->visible = 5;
            actor->data = &btlEnemies[j];
            actor->keys = record->unk8;
            actor->texture = record->unkC;
            actor->motion = record->motion;
            actor->shape = record->shape;
            actor->events = actor->nextEvents = record->motionFlags;
            actor->frame = actor->last = 0.0f;
            actor->end = (f32)actor->motion->frames - 1.0f;
            actor->speed = 0.5f;
            actor->frame = 0.0f;
            actor->last = 0.0f;
            actor->end = 0.0f;
            actor->life = 0x80;
            actor->step = 0;
            actor->state = 0;
            actor->unk100 = 0;
            actor->draw = 0;
            record->setup(actor, 0x80);
            actor->radius = record->speed;
            actor->unkEC = 0;
            actor->state = (void *)1;
            btlUnitCallbacks[actor->index] = 0;
            actor->unkF0 = 0;
            actor->unkF4 = 0;
            actor->unkF8 = 0;
            actor->unkFC = 0;
            actor->queued = 0x80;
            actor->unkE0 = 0;
            actor->unkAC = 0;
            actor->unkA4 = 0;
            actor->angle = 0;
            actor->unkB0 = 0;
            actor->unkB4 = actor->unkB8 = actor->unkBC = 1.0f;
            actor->unk10.x = actor->unk10.y = actor->unk10.z = actor->unk1C = 0.0f;
            actor->fade = 1.0f;
            actor->unkC0 = 0;
            actor->unkD0 = 0.0f;
            actor->unkD4 = 1.0f;
            actor->halted = 0;
            actor->flags = 0;
            actor->options = 0;
            actor->timer = 0;
            actor->skill = 5;
            ActorLoadEnemyStats(actor, record);
            count++;
        }
    }
    btlEnemyCountAtStart = count;
    btlEnemiesLeft = count;
    if (gSpecialBattle) {
        NewEnemy *actor;

        for (place = 0, actor = (NewEnemy *)btlEnemyUnits; place < btlEnemiesLeft; place++, actor++) {
            actor->goal.x = actor->position.x = formation->enemies[place].x;
            actor->goal.y = actor->position.y = 0.0f;
            actor->goal.z = actor->position.z = formation->enemies[place].z;
        }
    } else {
        NewEnemy *actor;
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
        for (place = 0, actor = (NewEnemy *)btlEnemyUnits; place < btlEnemiesLeft; place++, actor++) {
            actor->goal.x = actor->position.x = formation->enemies[order[place]].x;
            actor->goal.y = actor->position.y = 0.0f;
            actor->goal.z = actor->position.z = formation->enemies[order[place]].z;
        }
    }
    total = 0;
    next = order;
    for (turn = 0, unit = (NewEnemy *)btlEnemyUnits; turn < btlEnemiesLeft; turn++, unit++) {
        total += unit->data->weight;
        *next++ = turn;
    }
    for (turn = 0, unit = (NewEnemy *)btlEnemyUnits, chance = weight; turn < btlEnemiesLeft; turn++, unit++, chance++) {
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
        unit = &((NewEnemy *)btlEnemyUnits)[order[turn]];
        unit->charge = 0.5f / btlEnemiesLeft * turn + base;
        unit->unkC4 = 200.0f - unit->charge * 200.0f;
    }
}

/* btlUnits + 4: the enemies */
/* Turns every unit still in the fight to its nearest opponent. */
void BtlUnitsFaceNearest(void) {
    Actor *enemy;
    Actor *member;
    Actor *other;
    f32 best;
    s32 i;
    s32 j;

    for (i = 4, enemy = btlEnemyUnits; i < 12; i++, enemy++) {
        if (enemy->life >= 0x40) {
            best = 99999.9f;
            for (other = btlUnits, j = 0; j < 4; j++, other++) {
                if (other->life >= 0x40 && DISTANCE(other, enemy) < best) {
                    best = DISTANCE(other, enemy);
                    enemy->target = j;
                }
            }
            other = &btlUnits[enemy->target];
            enemy->angle = ANGLE(other->position.x - enemy->position.x, other->position.z - enemy->position.z);
        }
    }
    for (i = 0, member = btlUnits; i < 4; i++, member++) {
        if (member->life >= 0x40) {
            best = 99999.9f;
            for (other = btlEnemyUnits, j = 4; j < 12; j++, other++) {
                if (other->life >= 0x40 && DISTANCE(member, other) < best) {
                    best = DISTANCE(member, other);
                    member->target = j;
                }
            }
            other = &btlEnemyUnits[member->target - 4];
            member->angle = ANGLE(other->position.x - member->position.x, other->position.z - member->position.z);
        }
    }
}

void BtlPlaceUnits(Owner *owner) {
    Point points[8];
    Point corners[4];
    Part *part;
    s32 count = 0;
    Point *p = points;
    for (part = owner->model->next->child; part != 0 && count < 8; part = part->next) {
        p->x = part->x;
        p->z = part->z;
        p++;
        count++;
    }
    for (part = owner->model->child; part != 0 && count < 8; part = part->next) {
        p->x = part->x;
        p->z = part->z;
        p++;
        count++;
    }
    for (; count < 8; count++) {
        p->x = 0;
        p->z = 0;
        p++;
    }
    {
        Point *corner = corners;
        for (part = owner->model->next->next->child; part != 0; part = part->next) {
            corner->x = part->x;
            corner->z = part->z;
            corner++;
        }
    }
    BtlPartyCreate(points);
    BtlEnemiesCreate(points);
    BtlUnitsFaceNearest();
}
