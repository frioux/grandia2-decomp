/* A party member's skills and spells: casting and moving in. */
#pragma oldas
#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    s32 actor;
    s32 unk4;
    s32 step;
} LineWork;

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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 unk0[0x3C];
    Motion *charge;
    Motion *start;
    Motion *wait;
    u8 unk48[0x2C];
    void *chargeArg;
    void *startArg;
    void *waitArg;
} CastData;

typedef struct {
    u8 unk0[0x28];
    Motion *motion;
    Motion *shape;
    void *events;
    void *nextEvents;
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

typedef struct {
    u8 unk0[0x1E];
    s16 time;
    s16 delay;
    u8 unk22[0x4A];
} CastMove;

/* A record of the party's moves (SYS.AFS:7). */
typedef struct {
    u8 unk0[2];
    u8 name[0x12];
    s16 cost;
    u8 unk16[0xC];
    s16 recovery;
    u8 unk24[0x48];
} NamedMove;

typedef struct {
    u8 unk0[0x40];
    Motion *ready;
    Motion *act;
    u8 unk48[0x30];
    void *readyEvents;
} LocalMemberData;

typedef struct {
    s32 actor;
    u8 unk4[0x24];
    Motion *motion;
    Motion *shape;
    void *events;
    void *nextEvents;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    u8 unk48[0x30];
    s32 move;
    u8 unk7C[0x4];
    Vec home;
    Vec position;
    u8 unk98[0x28];
    s32 unkC0;
    s32 unkC4;
    f32 time;
    u8 unkCC[0x54];
    LocalMemberData *data;
    u8 unk124[0x1C];
    s32 maxMp;
    s32 mp;
    u8 unk148[0x78];
    u32 flags;
} PartyObject;

typedef struct {
    u8 unk0[0x22];
    s16 distance;
    u8 unk24[0x48];
} Unk161AF0;

typedef struct {
    u8 unk0[0x74];
    s32 variant;
    u8 unk78[0x70];
    void (*handler)(void);
    void (*previous)(void);
} Actor1567C8;

extern ActorLines *btlMoveVoices;
extern Move *gPartyMoves;
extern void *btlReadBuffer;
extern void VoicePlayStream(s32 sound);
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *PackEntryCopy(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BattleFree(void *block);
extern s32 btlEnemiesLeft;
extern void BtlUnitSetState(Actor *, s32);
extern void FxCastAuraStart(Caster *);
extern s32 BtlUnitTurnToTarget(Actor *);
extern f32 btlUnitSpCostRate[];
extern f32 btlUnitRecoveryBonus[];
extern void BtlLightFadeStart(PartyObject *object, s32 b, s32 c, f32 d);
extern void BtlSchedActStart(PartyObject *object);
extern void MessageShow(u8 *text, s32 length, s32 frames);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);
extern void BtlSchedActFinish(s32 actor);
extern void BtlEnemyStateNone(void);
extern void BtlEnemyStateWait(void);
extern void BtlEnemyStateHitRecover(void);
extern void BtlEnemyStateHitBlocked(void);
extern void BtlEnemyStateHit(void);
extern void BtlEnemyStateDie(void);
extern void BtlEnemyStateEvade(void);
extern void ActionEnemyChargeMove(void);
extern void ActionEnemyMeleeMove(void);
extern void ActionEnemyCastMove(void);

void BtlChrMoveLoadUpdate(Actor *object) {
    LoadWork *work = (LoadWork *)((LineWork *)object->work);
    s32 *record = ((s32 *)object->data);
    u8 *stream;
    s32 status[4];

    switch (work->step) {
    case 1: {
        s32 move = object->command - 1;

        VoicePlayStream(((btlMoveVoices + *record) - 1)->line[move][syRand() * (1.0f / 32768) < 0.5f ? 0 : 1]);
        work->step++;
        break;
    }
    case 2:
        switch (gPartyMoves[object->command].kind) {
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
        SET_MOTION(actor, data->start, data->startArg, 0.0f);
        FxCastAuraStart(actor);
        actor->step++;
    } else
        if ((actor->frame == actor->last) && (actor->motion == data->start)) {
        SET_MOTION(actor, data->wait, data->waitArg, 0.0f);
    }
    BtlUnitTurnToTarget(actor);
    if (actor->charge <= 0.0f) {
        actor->rate = 0.0f;
        actor->charge = 0.0f;
        BtlUnitSetState(actor, 0xA2);
        NO_TAIL_CALL();
    }
}

/* Starts a party move that the member's module performs: pays for it and calls
 * out its name. */
s32 ActionPartyMoveBegin(PartyObject *object) {
    NamedMove *move = &((NamedMove *)gPartyMoves)[object->move];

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
    if (object->motion != object->data->ready && object->motion != object->data->act) {
        SET_MOTION(object, object->data->ready, object->data->readyEvents, 0.0f);
    }
    return 1;
}

void BtlChrStartRecovery(Actor *object) {
    BtlUnitSetState(object, 0x80);
    object->turnPhase = 1;
    object->charge = ((Unk161AF0 *)gPartyMoves)[object->command].distance * 0.0001f - btlUnitRecoveryBonus[object->index];
    BtlLightFadeStart((PartyObject *)0, 0x10, 0x20, 0.0f);
    SoundSetVolume(0x7E, 0xFF, 0xF5);
    BtlSchedActFinish(object->index);
}

/* Picks the per-frame handler for an action number. */
void ActionSetHandler(Actor1567C8 *actor, s32 action) {
    switch (action) {
    case 2:
        actor->handler = BtlEnemyStateDie;
        break;
    case 0x40:
        actor->handler = BtlEnemyStateHitRecover;
        break;
    case 0x45:
        actor->handler = BtlEnemyStateHitBlocked;
        break;
    case 0x41:
        actor->handler = BtlEnemyStateHit;
        break;
    case 0x42:
        actor->handler = BtlEnemyStateHit;
        break;
    case 0x44:
        actor->handler = BtlEnemyStateEvade;
        break;
    case 0x7F:
        actor->handler = actor->previous;
        break;
    case 0x80:
        actor->handler = BtlEnemyStateWait;
        break;
    case 0xA4:
        actor->handler = ActionEnemyChargeMove;
        break;
    case 0xA5:
        if (actor->variant == 0) {
            actor->handler = ActionEnemyMeleeMove;
        } else {
            actor->handler = ActionEnemyCastMove;
        }
        break;
    default:
        actor->handler = BtlEnemyStateNone;
        break;
    }
}
