#include "common.h"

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
} EnemyData;

typedef struct {
    s32 actor;
    u8 unk4[0x54];
    s32 target;
    u8 unk5C[0x18];
    s32 move;
    u8 unk78[8];
    Vec home;
    Vec position;
    u8 unk98[0x28];
    s32 unkC0;
    s32 unkC4;
    f32 time;
    u8 unkCC[0x54];
    EnemyData *data;
    u8 unk124[0x14];
    s32 maxSp;
    s32 sp;
    s32 maxMp;
    s32 mp;
    u8 unk148[0x78];
    u32 flags;
} Object;

extern void BtlUnitSetState(Object *object, s32 command);
extern void BtlLightFadeStart(Object *object, s32 b, s32 c, f32 d);
extern void BtlSchedActStart(Object *object);
extern void MessageShow(u8 *text, s32 length, s32 frames);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);

/* Starts the enemy's chosen move: pays for it and calls out its name. */
s32 BtlEnemyMoveBegin(Object *object) {
    EnemyData *can = object->data;
    EnemyMove *move = &can->moves[object->move];

    if (move->cost > 0 && (object->sp < move->cost || (object->flags & 0x20))) {
        goto fail;
    }
    if (move->cost2 > 0 && (object->mp < move->cost2 || (object->flags & 0x40))) {
    fail:
        can = 0;
    }
    if (!(object->flags & 8)) {
        switch ((s8)(move->targets - 1)) {
        case 7:
            if (object->target != object->actor) {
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
        object->time = move->recovery * 0.0001f;
        object->position = object->home;
        BtlUnitSetState(object, 0x80);
        return 0;
    }
    object->sp -= move->cost;
    if (object->sp < 0) {
        object->sp = 0;
    } else if (object->maxSp < object->sp) {
        object->sp = object->maxSp;
    }
    object->mp -= move->cost2;
    if (object->mp < 0) {
        object->mp = 0;
    } else if (object->maxMp < object->mp) {
        object->mp = object->maxMp;
    }
    if (move->unnamed == 0) {
        BtlLightFadeStart(object, 1, 0x20, 0.25f);
        BtlSchedActStart(object);
        MessageShow(move->name, 0x12, 0xB4);
        SoundSetVolume(0x7E, 0xE0, 0xF5);
    }
    return 1;
}
