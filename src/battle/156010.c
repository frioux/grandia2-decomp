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
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BattleFree(void *block);

void BtlChrMoveLoadUpdate(Object *object) {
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
        work->unk0 = BtlChunkUnpackAlloc(&stream);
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
extern s32 btlEnemiesLeft;
extern void BtlUnitSetState(Caster *, s32);
extern void FxCastAuraStart(Caster *);
extern void BtlUnitTurnToTarget(Caster *);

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

void BtlChrStateSpecialCast(Caster *actor) {
    CastData *data = actor->data;
    if (btlEnemiesLeft <= 0) {
        actor->goal = actor->position;
        BtlUnitSetState(actor, 0x83);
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
        FxCastAuraStart(actor);
        actor->step++;
    } else
        if ((actor->frame == actor->last) && (actor->motion == data->start)) {
        SetMotion(actor, data->wait, data->waitArg, 0.0f);
    }
    BtlUnitTurnToTarget(actor);
    if (actor->charge <= 0.0f) {
        actor->rate = 0.0f;
        actor->charge = 0.0f;
        BtlUnitSetState(actor, 0xA2);
        NO_TAIL_CALL();
    }
}

/* A record of the party's moves (SYS.AFS:7). */
typedef struct {
    u8 unk0[2];
    u8 name[0x12];
    s16 cost;
    u8 unk16[0xC];
    s16 recovery;
    u8 unk24[0x48];
} PartyMove;

typedef struct {
    u8 unk0[0x40];
    Motion *ready;
    Motion *act;
    u8 unk48[0x30];
    void *readyMotion;
} MemberData;

typedef struct {
    s32 actor;
    u8 unk4[0x24];
    Motion *animation;
    s32 unk2C;
    void *motion;
    void *motion2;
    f32 frame;
    f32 unk3C;
    f32 frame2;
    f32 lastFrame;
    u8 unk48[0x30];
    s32 move;
    u8 unk7C[4];
    Vec home;
    Vec position;
    u8 unk98[0x28];
    s32 unkC0;
    s32 unkC4;
    f32 time;
    u8 unkCC[0x54];
    MemberData *data;
    u8 unk124[0x1C];
    s32 maxMp;
    s32 mp;
    u8 unk148[0x78];
    u32 flags;
} PartyObject;

extern f32 btlUnitSpCostRate[];
extern f32 btlUnitRecoveryBonus[];
extern void BtlLightFadeStart(PartyObject *object, s32 b, s32 c, f32 d);
extern void BtlSchedActStart(PartyObject *object);
extern void MessageShow(u8 *text, s32 length, s32 frames);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);

static inline void SetReady(PartyObject *object, Motion *animation, void *motion, f32 start) {
    u32 frames = animation->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    object->motion2 = motion;
    object->frame2 = start;
    object->motion = motion;
    object->frame = start;
    object->animation = animation;
    object->lastFrame = (f32)frames - 1.0f;
}

/* Starts a party move that the member's module performs: pays for it and calls
 * out its name. */
s32 ActionPartyMoveBegin(PartyObject *object) {
    PartyMove *move = &((PartyMove *)gPartyMoves)[object->move];

    if (btlEnemiesLeft <= 0) {
        object->position = object->home;
        BtlUnitSetState((Caster *)object, 0x83);
        return 0;
    }
    if ((object->flags & 0x40) && object->move != 0x65) {
        object->unkC0 = 1;
        object->time = move->recovery * 0.0001f - btlUnitRecoveryBonus[object->actor];
        BtlUnitSetState((Caster *)object, 0x80);
        object->position = object->home;
        return 0;
    }
    object->mp -= (s32)floorf(move->cost * btlUnitSpCostRate[object->actor] + 0.001f);
    if (object->mp < 0) {
        object->mp = 0;
    } else if (object->maxMp < object->mp) {
        object->mp = object->maxMp;
    }
    BtlSchedActStart(object);
    MessageShow(move->name, 0x12, 0xB4);
    BtlLightFadeStart(object, 1, 0x20, 0.25f);
    SoundSetVolume(0x7E, 0xE0, 0xF5);
    if (object->animation != object->data->ready && object->animation != object->data->act) {
        SetReady(object, object->data->ready, object->data->readyMotion, 0.0f);
    }
    return 1;
}
