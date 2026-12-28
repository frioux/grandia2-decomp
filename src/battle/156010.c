#include "common.h"
#pragma oldas
#include "battle.h"
#include "slots.h"

typedef struct {
    s32 actor;
    s32 unk4;
    s32 step;
} LineWork;

typedef struct {
    u8 unk0[0x78];
    s32 move;
    u8 unk7C[0x9C];
    LineWork *work;
    s32 unk11C;
    s32 *record;
} Object;

/* Per actor: two lines for each move, one picked at random. */
typedef struct {
    s16 line[40][2];
} ActorLines;

typedef struct {
    u8 unk0[0x17];
    s8 kind;
    u8 unk18[0x54];
} Move;

typedef struct {
    void *unk0;
    void *unk4;
    s32 step;
} LoadWork;

extern ActorLines *btlMoveVoices;
extern Move *gPartyMoves;
extern void *btlReadBuffer;
extern void VoicePlayStream(s32 sound);
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *PackEntryCopy(s32 *pack, s32 i);
extern void *func_0010F748(u8 **stream);
extern void BattleFree(void *block);

void func_00156010(Object *object) {
    LoadWork *work = (LoadWork *)object->work;
    s32 *record = object->record;
    u8 *stream;
    s32 status[4];

    switch (work->step) {
    case 1: {
        s32 move = object->move - 1;

        VoicePlayStream(((btlMoveVoices + *record) - 1)->line[move][syRand() * (1.0f / 32768) < 0.5f ? 0 : 1]);
        work->step++;
        break;
    }
    case 2:
        switch (gPartyMoves[object->move].kind) {
        case 3:
        case 6:
        case 10:
            if (ArchiveReadAsync(4, (*record - 1) * 16 | 9, 0) != 0) {
                work->step++;
            }
            break;
        default:
            if (ArchiveReadAsync(4, (*record - 1) * 16 | 8, 0) != 0) {
                work->step++;
            }
            break;
        }
        break;
    case 3:
        stream = PackEntry(btlReadBuffer, 0);
        work->unk0 = func_0010F748(&stream);
        work->unk4 = PackEntryCopy(btlReadBuffer, 1);
        BattleFree(btlReadBuffer);
        work->step++;
        break;
    case 4:
        mSdGetStatus(0x7D, status);
        if ((u32)(*(u8 *)status - 1) < 2) {
            work->step = 0;
        }
        break;
    }
}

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
    u8 unk0[0x3C];
    Motion *charge;
    Motion *start;
    Motion *wait;
    u8 unk48[0x2C];
    s32 chargeArg;
    s32 startArg;
    s32 waitArg;
} CastData;
typedef struct  {
    u8 unk0[0x28];
    Motion *motion;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    u8 unk48[0xC];
    s32 step;
    u8 unk58[0x20];
    s32 move;
    s32 pattern;
    Vec position;
    Vec goal;
    u8 unk98[0x30];
    f32 charge;
    f32 rate;
    u8 unkD0[0x50];
    CastData *data;
} Caster;
typedef struct  {
    u8 unk0[0x1E];
    s16 time;
    s16 delay;
    u8 unk22[0x4A];
} CastMove;
extern s32 D_00164ACC;
extern void func_0011A2C8(Caster *, s32);
extern void func_0012D148(Caster *);
extern void func_0010C1B0(Caster *);

static inline void SetMotion(Caster *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames = motion->frames;
    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->unk34 = flags;
    actor->unk30 = flags;
    actor->last = start;
    actor->frame = start;
    actor->motion = motion;
    actor->end = ((f32) frames) - 1.0f;
}

void func_00156218(Caster *actor) {
    CastData *data = actor->data;
    if (D_00164ACC <= 0) {
        actor->goal = actor->position;
        func_0011A2C8(actor, 0x83);
        return;
    }
    if (actor->step == 0) {
        CastMove *move = &((CastMove *)gPartyMoves)[actor->move];
        switch (actor->pattern) {
            case 2:
                actor->rate = 1.0f / ((f32) (((move->time - move->delay) * 0.75) + move->delay));
                break;
            case 3:
                actor->rate = 1.0f / ((f32) (((move->time - move->delay) * 0.55) + move->delay));
                break;
            case 4:
                actor->rate = 1.0f / ((f32) (((move->time - move->delay) * 0.4) + move->delay));
                break;
            case 5:
                actor->rate = 1.0f / move->delay;
                break;
            default:
                actor->rate = 1.0f / move->time;
                break;
        }
        SetMotion(actor, data->start, data->startArg, 0.0f);
        func_0012D148(actor);
        actor->step++;
    } else
        if ((actor->frame == actor->last) && (actor->motion == data->start)) {
        SetMotion(actor, data->wait, data->waitArg, 0.0f);
    }
    func_0010C1B0(actor);
    if (actor->charge <= 0.0f) {
        actor->rate = 0.0f;
        actor->charge = 0.0f;
        func_0011A2C8(actor, 0xA2);
        NO_TAIL_CALL();
    }
}
