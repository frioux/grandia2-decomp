/* A party member using an item or a skill that loads its own files. */
#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "slots.h"
#include "battle.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    Motion *motion;
    void *events;
    s32 sound;
    s32 busy;
} Work;

typedef struct {
    u8 unk0[4];
    u32 unk4;
} Model;

typedef struct {
    s32 character;
    u8 unk4[4];
    void *unk8;
    u8 unkC[0x1C];
    void *unk28;
    u8 unk2C[0x4];
    void *unk30;
    u8 unk34[0x4];
    Motion *motion;
    u8 unk3C[0x34];
    void *events;
    u8 unk74[0x64];
    Model *model;
} ActorData;

typedef struct {
    u8 unk0[0x3E];
    s8 kind;
    u8 unk3F[0x11];
} Item;

typedef struct {
    u8 unk0[0x1E];
    s16 weight;
    u8 unk20[0x30];
} CharacterStats;

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
    s32 state;
} LoadWork;

/* A battle object as far as its loading routines use it. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 move;
    s32 state;
} LoadWork_153748;

extern Item *gItems;
extern CharacterStats *btlChrParams;
extern s32 *btlReadBuffer;
extern void BtlSchedActStart(Actor *actor);
extern void MessageShow(u8 *text, s32 length, s32 frames);
extern void CameraStart(s32 a, s32 b, Actor *actor, void (*f)(void));
extern Work *BattleAlloc(s32 size);
extern s32 BtlMotionEventFind(Actor *, s32, s32 *);
extern u8 *PackEntry(s32 *pack, s32 i);
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BattleFree(void *block);
extern void BtlUnitPartDispClear(s32 index);
extern void ModelSwapNode(void *a, void *b, void *c);
extern void BtlChunkUnpack(u8 **stream, void *model);
extern void ModelTexIdAdd(void *model, u32 data);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlSchedActFinish(s32 index);
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);
extern void *PackEntryCopy(s32 *pack, s32 i);

void BtlCamProcUseItem(void *arg0, void *arg1);
void PartyItemMotionLoad(Actor *object);
void PartyItemWeaponLoad(Actor *object);

void ActionPartyUseItem(Actor *actor) {
    Work *work = ((Work *)actor->work);
    ActorData *data = ((ActorData *)actor->data);
    switch (actor->state) {
    case 0:
        actor->charge = (actor->rate = 0.0f);
        BtlSchedActStart(actor);
        MessageShow((u8 *)(&gItems[actor->command]), 0x12, 0xB4);
        CameraStart(0, 0, actor, BtlCamProcUseItem);
        actor->step = 0;
        actor->state++;
        break;
    case 1:
        switch (actor->step) {
        case 0:
            ((Work *)actor->work) = BattleAlloc(0x10);
            work = ((Work *)actor->work);
            work->busy = 1;
            actor->time = 0;
            actor->step++;
        case 1:
            PartyItemMotionLoad(actor);
            if ((work->busy == 0) && (actor->time >= 0x10)) {
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 2:
        switch (actor->step) {
        case 0:
            SET_MOTION_SHAPE(actor, work->motion, NULL, work->events, 0.0f);
            actor->nextEvents = 0;
            actor->last = actor->end;
            if (data->character == 1) {
                work->busy = 1;
                if (gItems[actor->command].kind == 1) {
                    work->sound = 2;
                } else if (gItems[actor->command].kind == 0xE) {
                    work->sound = 1;
                } else if (gItems[actor->command].kind == 0xF) {
                    work->sound = 0;
                } else {
                    work->busy = 0;
                    work->sound = -1;
                }
            } else if (data->character == 7) {
                work->busy = 1;
                if (gItems[actor->command].kind == 0x12) {
                    work->sound = 0;
                } else if (gItems[actor->command].kind == 0x13) {
                    work->sound = 1;
                } else {
                    work->busy = 0;
                    work->sound = -1;
                }
            } else {
                work->busy = 0;
                work->sound = -1;
            }
            actor->step++;
        case 1:
            if (work->sound >= 0) {
                PartyItemWeaponLoad(actor);
            }
            if (BtlMotionEventFind(actor, 3, 0)) {
                actor->speed = 0.0f;
            }
            if ((work->busy == 0) && (actor->speed == 0.0f)) {
                actor->time = 0;
                actor->step++;
            }
            break;
        case 2:
            if (actor->time == 1) {
                if (work->sound >= 0) {
                    u8 *entry = PackEntry(btlReadBuffer, 0);
                    BattleFree(BtlChunkUnpackAlloc(&entry));
                    BtlUnitPartDispClear(actor->index);
                    ModelSwapNode(&data->unk8, &data->unk30, data->unk28);
                    BtlChunkUnpack(&entry, data->unk30);
                    ModelTexIdAdd(data->unk30, data->model->unk4);
                    ModelSwapNode(&data->unk8, &data->unk30, data->unk28);
                }
            } else if (actor->time == 2) {
                if (work->sound >= 0) {
                    Model *model;
                    (*((void (**)(void *))njSetTextureSlot))(actor->texture);
                    model = data->model;
                    (*((void (**)(u32, u8 *, s32, s32))njReLoadTextureNumSlot))(
                        model->unk4, PackEntry(btlReadBuffer, 1) + 0x20, 0x40000000, 0);
                    BattleFree(btlReadBuffer);
                }
                actor->step++;
                actor->speed = 0.5f;
            }
            break;
        case 3:
            if (actor->frame == actor->last) {
                SET_MOTION(actor, data->motion, data->events, 0.0f);
                actor->unkC0 = 1;
                actor->charge = btlChrParams[data->character - 1].weight * 0.0001f;
                actor->goal = actor->position;
                BtlUnitSetState(actor, 0x80);
                BtlSchedActFinish(actor->index);
                CameraStart(1, 0x40, 0, 0);
                BattleFree(work->motion);
                BattleFree((void *)work->events);
                BattleFree(((Work *)actor->work));
            }
            break;
        }
        break;
    }
}

void PartyItemMotionLoad(Actor *object) {
    LoadWork_153748 *work = object->work;
    s32 *record = ((s32 *)object->data);
    u8 *stream;

    if (work->state == 1) {
        if (ArchiveReadAsync(4, (*record - 1) * 16 | 4, 0) != 0) {
            stream = PackEntry(btlReadBuffer, 0);
            work->unk0 = BtlChunkUnpackAlloc(&stream);
            work->unk4 = PackEntryCopy(btlReadBuffer, 1);
            BattleFree(btlReadBuffer);
            work->state = 0;
        }
    }
}

static inline s32 PartyEntry(s32 character, s32 i) {
    return (character - 1) * 16 + i;
}

void PartyItemWeaponLoad(Actor *object) {
    LoadWork_153748 *work = object->work;
    s32 *record = ((s32 *)object->data);

    if (work->state == 1) {
        s32 extra = 5;

        if (ArchiveReadAsync(4, ((*record - 1) << 4) + (work->move + extra), 0) != 0) {
            work->state = 0;
        }
    }
}

void BtlCamProcUseItem(void *arg0, void *arg1) {
    f32 new_var;
    void *temp_v1;
    if ((*((s32 *) (((u8 *) arg1) + 8))) == 0) {
        temp_v1 = *((void **) (((u8 *) arg1) + 0xC));
        *((s32 *) (((u8 *) arg0) + 0x4C)) = 0x3C00;
        *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
        *((f32 *) (((u8 *) arg0) + 0x34)) = (f32) (*((f32 *) (((u8 *) temp_v1) + 0x80)));
        *((f32 *) (((u8 *) arg0) + 0x38)) = 80.0f;
        new_var = (f32) (*((f32 *) (((u8 *) temp_v1) + 0x88)));
        *((s32 *) (((u8 *) arg1) + 8)) = (s32) ((*((s32 *) (((u8 *) arg1) + 8))) + 1);
        *((f32 *) (((u8 *) arg0) + 0x58)) = 180.0f;
        *((f32 *) (((u8 *) arg0) + 0x3C)) = new_var;
    }
}
