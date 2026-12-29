#include "common.h"
#include "btl_motion.h"
#include "slots.h"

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
    u8 unk2C[4];
    void *unk30;
    u8 unk34[4];
    Motion *motion;
    u8 unk3C[0x34];
    void *events;
    u8 unk74[0x64];
    Model *model;
} ActorData;
typedef struct {
    s32 index;
    u8 unk4[0x20];
    void *texture;
    Motion *motion;
    Motion *shape;
    void *events;
    void *nextEvents;
    f32 frame;
    f32 unk3C;
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 unk4C;
    s32 state;
    s32 step;
    u8 unk58[0x20];
    s32 move;
    u8 unk7C[4];
    Vec3 position;
    Vec3 goal;
    u8 unk98[0x28];
    s32 charge;
    u8 unkC4[4];
    f32 unkC8;
    f32 unkCC;
    u8 unkD0[0x48];
    Work *work;
    u8 unk11C[4];
    ActorData *data;
} Actor;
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
extern Item *gItems;
extern CharacterStats *btlChrParams;
extern s32 *btlReadBuffer;
extern void BtlSchedActStart(Actor *actor);
extern void MessageShow(u8 *text, s32 length, s32 frames);
extern void CameraStart(s32 a, s32 b, Actor *actor, void (*f)(void));
extern void BtlCamProcUseItem(void);
extern Work *BattleAlloc(s32 size);
extern void PartyItemMotionLoad(Actor *actor);
extern void PartyItemWeaponLoad(Actor *actor);
extern s32 BtlMotionEventFind(Actor *actor, s32 key, s32 *value);
extern u8 *PackEntry();
extern void *BtlChunkUnpackAlloc(u8 **stream);
extern void BattleFree(void *block);
extern void BtlUnitPartDispClear(s32 index);
extern void ModelSwapNode(void *a, void *b, void *c);
extern void BtlChunkUnpack(u8 **stream, void *model);
extern void ModelTexIdAdd(void *model, u32 data);
extern void BtlUnitSetState(Actor *actor, s32 command);
extern void BtlSchedActFinish(s32 index);

void ActionPartyUseItem(Actor *actor) {
    Work *work = actor->work;
    ActorData *data = actor->data;
    switch (actor->state) {
    case 0:
        actor->unkC8 = (actor->unkCC = 0.0f);
        BtlSchedActStart(actor);
        MessageShow((u8 *)(&gItems[actor->move]), 0x12, 0xB4);
        CameraStart(0, 0, actor, BtlCamProcUseItem);
        actor->step = 0;
        actor->state++;
        break;
    case 1:
        switch (actor->step) {
        case 0:
            actor->work = BattleAlloc(0x10);
            work = actor->work;
            work->busy = 1;
            actor->unk4C = 0;
            actor->step++;
        case 1:
            PartyItemMotionLoad(actor);
            if ((work->busy == 0) && (actor->unk4C >= 0x10)) {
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
                if (gItems[actor->move].kind == 1) {
                    work->sound = 2;
                } else if (gItems[actor->move].kind == 0xE) {
                    work->sound = 1;
                } else if (gItems[actor->move].kind == 0xF) {
                    work->sound = 0;
                } else {
                    work->busy = 0;
                    work->sound = -1;
                }
            } else if (data->character == 7) {
                work->busy = 1;
                if (gItems[actor->move].kind == 0x12) {
                    work->sound = 0;
                } else if (gItems[actor->move].kind == 0x13) {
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
                actor->unk3C = 0.0f;
            }
            if ((work->busy == 0) && (actor->unk3C == 0.0f)) {
                actor->unk4C = 0;
                actor->step++;
            }
            break;
        case 2:
            if (actor->unk4C == 1) {
                if (work->sound >= 0) {
                    u8 *entry = PackEntry(btlReadBuffer, 0);
                    BattleFree(BtlChunkUnpackAlloc(&entry));
                    BtlUnitPartDispClear(actor->index);
                    ModelSwapNode(&data->unk8, &data->unk30, data->unk28);
                    BtlChunkUnpack(&entry, data->unk30);
                    ModelTexIdAdd(data->unk30, data->model->unk4);
                    ModelSwapNode(&data->unk8, &data->unk30, data->unk28);
                }
            } else if (actor->unk4C == 2) {
                if (work->sound >= 0) {
                    Model *model;
                    (*((void (**)(void *))njSetTextureSlot))(actor->texture);
                    model = data->model;
                    (*((void (**)(u32, u8 *, s32, s32))njReLoadTextureNumSlot))(
                        model->unk4, PackEntry(btlReadBuffer, 1) + 0x20, 0x40000000, 0);
                    BattleFree(btlReadBuffer);
                }
                actor->step++;
                actor->unk3C = 0.5f;
            }
            break;
        case 3:
            if (actor->frame == actor->last) {
                SET_MOTION(actor, data->motion, data->events, 0.0f);
                actor->charge = 1;
                actor->unkC8 = btlChrParams[data->character - 1].weight * 0.0001f;
                actor->goal = actor->position;
                BtlUnitSetState(actor, 0x80);
                BtlSchedActFinish(actor->index);
                CameraStart(1, 0x40, 0, 0);
                BattleFree(work->motion);
                BattleFree((void *)work->events);
                BattleFree(actor->work);
            }
            break;
        }
        break;
    }
}
