#include "common.h"
#include "btl_actor.h"

typedef struct {
    f32 x, y, z;
} Vec;

/* One of an enemy's own moves, in its data file. */
typedef struct {
    u8 name[0x12];
    s16 cost;
    s16 cost2;
    u8 unk16[8];
    u8 targets;
    s8 unnamed;
    u8 unk20[8];
    s16 recovery;
    u8 unk2A[0x12];
} EnemyMove;

typedef struct {
    u8 unk0[0xDC];
    EnemyMove moves[1];
} LocalEnemyData;

extern void BtlUnitSetState(Actor *object, s32 command);
extern void BtlLightFadeStart(Actor *object, s32 b, s32 c, f32 d);
extern void BtlSchedActStart(Actor *object);
extern void MessageShow(u8 *text, s32 length, s32 frames);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);

/* Starts the enemy's chosen move: pays for it and calls out its name. */
s32 BtlEnemyMoveBegin(Actor *object) {
    LocalEnemyData *can = ((EnemyData *)object->data);
    EnemyMove *move = &can->moves[object->skill];

    if (move->cost > 0 && (object->points < move->cost || (object->status & 0x20))) {
        goto fail;
    }
    if (move->cost2 > 0 && (object->points2 < move->cost2 || (object->status & 0x40))) {
    fail:
        can = 0;
    }
    if (!(object->status & 8)) {
        switch ((s8)(move->targets - 1)) {
        case 7:
            if (object->target != object->index) {
                can = 0;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 10:
        case 11:
            if (object->target <= 3) {
                can = 0;
            }
            break;
        case 9:
            break;
        default:
            if (object->target >= 4) {
                can = 0;
            }
            break;
        }
    }
    if (can == 0) {
        object->unkC0 = 1;
        object->charge = move->recovery * 0.0001f;
        object->goal = object->position;
        BtlUnitSetState(object, 0x80);
        return 0;
    }
    object->points -= move->cost;
    if (object->points < 0) {
        object->points = 0;
    } else if (object->maxPoints < object->points) {
        object->points = object->maxPoints;
    }
    object->points2 -= move->cost2;
    if (object->points2 < 0) {
        object->points2 = 0;
    } else if (object->maxPoints2 < object->points2) {
        object->points2 = object->maxPoints2;
    }
    if (move->unnamed == 0) {
        BtlLightFadeStart(object, 1, 0x20, 0.25f);
        BtlSchedActStart(object);
        MessageShow(move->name, 0x12, 0xB4);
        SoundSetVolume(0x7E, 0xE0, 0xF5);
    }
    return 1;
}
