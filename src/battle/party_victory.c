/* The party's victory poses: loading their motions and playing them. */
#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "slots.h"
#include "btl_files.h"
#include "btl_camera.h"
#include "btl_pad.h"
#include "btl_sound.h"
#include "btl_fx.h"
#include "btl_move.h"
#include "btl_unit.h"

#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283184))
#define RESET_MODEL(model)                                                                                             \
    model.events = 0;                                                                                                  \
    model.flags &= ~7;                                                                                                 \
    model.unk8 = model.unkC = model.unk10 = 0.0f;                                                                      \
    model.unk14 = model.unk18 = model.unk1C = 0;                                                                       \
    model.scaleX = model.scaleY = model.scaleZ = 1.0f

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s32 record;
    u8 unk4[0x34];
    Motion *start;
    Motion *charge;
    u8 unk40[0x30];
    void *startArg;
    void *chargeArg;
} ActorData;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 key;
} Point;

typedef struct {
    u32 flags;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    s32 sound;
    void *events;
} Model;

typedef struct {
    s32 state;
    f32 x;
    f32 y;
    f32 z;
    Model model;
} Thrown;

typedef struct {
    s32 state;
    f32 x;
    f32 y;
    f32 z;
    f32 rise;
    Model model;
    s32 spin;
} Tossed;

typedef struct {
    Motion *motion;
    void *events;
    s32 frames;
    s32 object;
    s32 running;
} Work;

typedef struct {
    s32 kind;
    u8 unk4[0x24];
    s32 key;
    u8 unk2C[0xC];
    void *motion;
    u8 unk3C[0x34];
    void *motionEvents;
} Data;

typedef struct {
    u8 unk0[0xC];
    f32 alpha;
    u8 unk10[0x38];
    s32 hp;
    u8 unk4C[0x34];
    f32 x;
    f32 y;
    f32 z;
    u8 unk8C[0x1C8];
} Unit;

typedef struct {
    s32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 unk10[4];
    u8 model[0x34];
    s32 unk48;
} Shape;

typedef struct {
    u8 unk0[0xC];
    Shape *shape;
} PropWork;

typedef struct {
    u8 unk0[0xA8];
    s32 angle;
    u8 unkAC[0x6C];
    PropWork *work;
} Object;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 x;
    f32 y;
    f32 z;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
} Sprite;

typedef struct {
    Sprite *sprite;
    s32 unk4;
} SpriteShape;

typedef struct {
    u8 unk0[0xC];
    SpriteShape *shape;
} SpriteWork;

typedef struct {
    u8 unk0[0x38];
    f32 unk38;
    u8 unk3C[0x44];
    f32 x;
    f32 y;
    f32 z;
    u8 unk8C[0xC];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    u32 colour[3];
    u8 unkB0[0x68];
    SpriteWork *work;
} SpriteObject;

typedef struct {
    u8 unk0[0xC];
    Shape *shape;
} CastWork;

typedef struct {
    void *unk0;
    void *unk4;
    s32 unk8;
    u32 **textures;
    s32 state;
} LoadWork;

typedef struct {
    u8 unk0[0x10];
    s32 state;
} Cast;

typedef struct {
    s32 character;
    u8 unk4[0xDC];
} Party;

typedef struct {
    void *file;
    u32 attr;
    u32 address;
} TexName;

typedef struct {
    u32 *pixels;
    u8 unk4[0x28];
} TexInfo;

extern s32 btlActingUnit;
extern s32 btlVictoryVariant;
extern s32 btlSpellPortraitStep;
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
void BtlCamProcCircleBehind(BattleCamera *camera, CameraShot *shot);
extern void ResultOpen(s32);
extern s32 BtlMotionEventFind(Actor *, s32, s32 *);
extern Model *ModelNodeGet(void *, s32 *);
extern void BtlUnitCalcModelPoints(Actor *, Point *, s32);
extern BtlTexList *btlVictoryPropTexList;
/* an array of one pointer here: as a plain pointer VictoryMotionLoad orders its loads differently */
extern s32 *btlReadBuffer[];
extern void *btlExitBank;
extern TexName btlResultPortraitTexNames[];
extern BtlTexList btlResultPortraitTexList;
extern s32 btlSpellPortraitIndex;
extern s32 btlSpellVoiceStreams[][3];

void VictoryMotionLoad(Actor *object);
void ResultPortraitLoad(Actor *actor);
void VictoryPropDraw(SpriteObject *object);
void VictoryThrownDraw(Object *object);
void VictoryTossedDraw(Actor *object);

void ActionPartyVictoryFollow(Actor *actor) {
    ActorData *data = ((ActorData *)actor->data);

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0: {
            Actor *target;

            if (data->record == 6) {
                actor->radius = 160.0f;
            }
            target = &btlUnits[actor->target];
            actor->goal = target->position;
            SET_MOTION(actor, data->charge, data->chargeArg, 0.0f);
            actor->fade = 1.0f;
            FxTraceStop(actor->index);
            actor->time = 0;
            actor->step++;
        }
        case 1:
            if (BtlUnitMoveToward(actor, &actor->goal, 3, actor->sheet.moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->sheet.paceScale : 0.01f), 200.0f) != 0 || actor->time >= 0x81) {
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            SET_MOTION(actor, data->start, data->startArg, 0.0f);
            actor->step++;
            actor->angle = (btlCameraFacingYaw + 0x6000) & 0xFFFF;
        case 1:
            BtlUnitMoveDir(actor, 0, 3, 0.0f);
            break;
        }
        break;
    }
}

void ActionPartyVictory(Actor *actor) {
    Data *data = ((Data *)actor->data);
    Work *work = ((Work *)actor->work);
    Point point;
    s32 key;
    s32 key2;
    Unit *unit;
    Point *pos;
    f32 limit;
    s32 angle;
    s32 i;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (btlVictoryVariant == 0) {
                MusicPlayStream(0x296);
            } else {
                MusicPlayStream(0x297);
            }

            SET_MOTION(actor, data->motion, data->motionEvents, 0.0f);
            actor->fade = 1.0f;
            actor->angle = (btlCameraFacingYaw + 0x6000) & 0xFFFF;
            FxTraceStop(actor->index);
            {
                Work *made = BattleAlloc(0x14);

                ((Work *)actor->work) = made;
                work = made;
                if (data->kind == 1) {
                    Thrown *thrown = BattleAlloc(0x44);

                    thrown->state = 0;
                    work->object = (s32)thrown;
                } else if (data->kind == 3) {
                    work->object = BattleAlloc(8);
                } else if (data->kind == 5) {
                    Tossed *tossed = BattleAlloc(0x4C);

                    tossed->state = 0;
                    work->object = (s32)tossed;
                }
                made->running = 1;
            }
            actor->step++;
        case 1:
            VictoryMotionLoad(actor);
            if (work->running == 0) {
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:

        SET_MOTION_SHAPE(actor, work->motion, NULL, work->events, 0.0f);
            actor->nextEvents = 0;
            actor->last = actor->end;
            work->frames = (s32)BtlMotionKeyTime(actor, 1, 0);
            if (data->kind == 1) {
                *(s32 *)work->object = 1;
            } else if (data->kind == 3) {
                actor->draw = VictoryPropDraw;
            } else if (data->kind == 5) {
                *(s32 *)work->object = 1;
            }
            CameraStart(0, 0, actor, BtlCamProcCircleBehind);
            work->running = 1;
            actor->time = 0;
            btlSpellPortraitStep = 1;
            actor->step++;
        case 1:
            ResultPortraitLoad(actor);
            if (work->running == 0) {
                VoicePlayStored();
                actor->step++;
            }
            break;
        case 2:
            if ((actor->time >= 9 && (btlPadPressed & 4)) || (f32)work->frames <= actor->frame) {
                ResultOpen(actor->index);
                actor->step = 0;
                actor->state++;
            }
            break;
        }
        break;
    case 2:
        unit = ((Unit *)btlUnits);
        pos = UnitPartPosition(actor->index, 1);
        limit = njSqrt((btlCameraShot.eye.x - pos->x) * (btlCameraShot.eye.x - pos->x) +
                       (btlCameraShot.eye.z - pos->z) * (btlCameraShot.eye.z - pos->z)) -
                200.0f;
        angle = ANGLE(btlCameraShot.eye.x - pos->x, btlCameraShot.eye.z - pos->z) - 0x2000;
        for (i = 0; i < 4; i++, unit++) {
            if (unit->hp >= 0x40 && i != actor->index) {
                if (limit < njSqrt((unit->x - pos->x) * (unit->x - pos->x) + (unit->z - pos->z) * (unit->z - pos->z)) &&
                    ((ANGLE(unit->x - pos->x, unit->z - pos->z) - angle) & 0xFFFF) < 0x4000) {
                    unit->alpha -= 0.0625f;
                    if (unit->alpha < 0.0f) {
                        unit->alpha = 0.0f;
                    }
                } else {
                    unit->alpha += 0.0625f;
                    if (unit->alpha > 1.0f) {
                        unit->alpha = 1.0f;
                    }
                }
            }
        }
        break;
    }
    if (data->kind == 1) {
        Thrown *thrown = work->object;

        if (thrown->state == 1 && BtlMotionEventFind(actor, 3, 0)) {
            key = data->key;
            thrown->model = *ModelNodeGet(actor->model, &key);
            RESET_MODEL(thrown->model);
            point.x = point.y = point.z = 0.0f;
            point.key = data->key;
            BtlUnitCalcModelPoints(actor, &point, 1);
            thrown->x = point.x;
            thrown->y = point.y;
            thrown->z = point.z;
            BtlUnitPartDispSet(actor, data->key, 0);
            thrown->state = 2;
            actor->draw = VictoryThrownDraw;
        }
    } else if (data->kind == 5) {
        Tossed *tossed = work->object;

        switch (tossed->state) {
        case 1:
            if (BtlMotionEventFind(actor, 3, 0)) {
                key2 = data->key;
                tossed->model = *ModelNodeGet(actor->model, &key2);
                RESET_MODEL(tossed->model);
                point.x = point.y = point.z = 0.0f;
                point.key = data->key;
                BtlUnitCalcModelPoints(actor, &point, 1);
                tossed->x = point.x;
                tossed->y = point.y + 50.0f;
                tossed->z = point.z;
                tossed->state = 2;
                tossed->rise = 18.5f;
                tossed->spin = 0;
                actor->draw = VictoryTossedDraw;
            }
            break;
        case 2:
            tossed->x += njSin(actor->angle - 0x4000) * 0.5f;
            tossed->z += njCos(actor->angle - 0x4000) * 0.5f;
            tossed->y += tossed->rise;
            tossed->rise -= 0.5f;
            tossed->spin -= 0x900;
            if (BtlMotionEventFind(actor, 3, 0)) {
                actor->draw = 0;
                tossed->state = 0;
            }
            break;
        }
    }
}

void VictoryThrownDraw(Object *object) {
    Shape *shape = object->work->shape;

    njPushMatrixEx();
    (*(s32 (**)(s32, f32, f32, f32))njTranslateSlot)(0, shape->x, shape->y, shape->z);
    njRotateY(0, object->angle);
    njRotateX(0, 0x4000);
    njCnkEasyDrawObject((u8 *)shape + 0x10);
    njPopMatrixEx();
}

void VictoryPropDraw(SpriteObject *object) {
    SpriteShape *shape = object->work->shape;
    Sprite *sprite;
    s32 arg;
    njSetTexture(btlVictoryPropTexList);
    sprite = shape->sprite;
    arg = shape->unk4;
    sprite->x = object->x + object->offsetX;
    sprite->unk14 = object->colour[0];
    sprite->y = object->y + object->offsetY;
    sprite->unk18 = object->colour[1];
    sprite->z = object->z + object->offsetZ;
    sprite->unk1C = object->colour[2];
    ((void (*)(Sprite *, s32, f32)) *(s32 *)njCnkEasyDrawMotionSlot)(sprite, arg, object->unk38);
}

void VictoryTossedDraw(Actor *object) {
    Shape *shape = ((PropWork *)object->work)->shape;

    njPushMatrixEx();
    (*(s32 (**)(s32, f32, f32, f32))njTranslateSlot)(0, shape->x, shape->y, shape->z);
    njRotateY(0, object->angle);
    njRotateX(0, shape->unk48);
    njCnkEasyDrawObject(shape->model);
    njPopMatrixEx();
}

void VictoryMotionLoad(Actor *object) {
    LoadWork *work = ((LoadWork *)object->work);
    s32 *record = ((s32 *)object->data);
    u8 *stream;
    u8 *next;
    u32 **textures;
    switch (work->state) {
    case 1:
        if (ArchiveReadAsync(4, ((*record - 1) * 16) | 2, 0)) {
            stream = PackEntry(btlReadBuffer[0], 0);
            work->unk0 = BtlChunkUnpackAlloc(&stream);
            work->unk4 = PackEntryCopy(btlReadBuffer[0], 1);
            btlVictoryPropTexList = 0;
            if (*record == 3) {
                work->state++;
            } else {
                BattleFree(btlReadBuffer[0]);
                work->state = 0;
            }
        }
        break;
    case 2:
        textures = work->textures;
        next = PackEntry(btlReadBuffer[0], 2);
        btlVictoryPropTexList = BtlChunkUnpackAlloc(&next);
        textures[0] = BtlChunkUnpackAlloc(&next);
        *textures[0] &= ~7;
        next = PackEntry(btlReadBuffer[0], 3);
        textures[1] = BtlChunkUnpackAlloc(&next);
        BtlTexListLoadPack(btlReadBuffer[0], btlVictoryPropTexList);
        BattleFree(btlReadBuffer[0]);
        work->state = 0;
        break;
    }
}

void ResultPortraitLoad(Actor *actor) {
    Cast *cast = ((Cast *)actor->work);
    ActorData *data = ((ActorData *)actor->data);

    switch (cast->state) {
    case 1:
        switch (btlSpellPortraitStep) {
        case 1:
            if (ArchiveReadAsync(2, 0x11, 0) != 0) {
                TexInfo infos[5];
                TexInfo *info = infos;
                TexName *name = btlResultPortraitTexNames;
                Party *party = btlParty;
                s32 i;

                for (i = 0; i < 4; i++, name++, info++, party++) {
                    s32 size[4];
                    s32 base;
                    u32 *header;

                    ((void (*)(TexInfo *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                        info, PackEntry(btlReadBuffer[0], party->character == 0 ? 0 : party->character - 1), 0, 0, 0);
                    header = ((u32 * (*)(s32 *, s32 *, u32 *)) * (s32 *)njLoadPvrHeaderSlot)(size, &base, info->pixels);
                    if (header != 0) {
                        header -= 2;
                        *header |= 0x8000;
                    }
                    ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                        name, info, 0, 0x40000000);
                }
                for (i = 0; i < 1; i++, name++, info++) {
                    s32 size[4];
                    s32 base;
                    u32 *header;

                    ((void (*)(TexInfo *, void *, s32, s32, s32)) * (s32 *)njSetTextureInfoSlot)(
                        info, PackEntry(btlReadBuffer[0], i + 7), 0, 0, 0);
                    header = ((u32 * (*)(s32 *, s32 *, u32 *)) * (s32 *)njLoadPvrHeaderSlot)(size, &base, info->pixels);
                    if (header != 0) {
                        header -= 2;
                        *header |= 0x8000;
                    }
                    ((void (*)(TexName *, TexInfo *, s32, s32)) * (s32 *)njSetTextureNameSlot)(
                        name, info, 0, 0x40000000);
                }
                btlResultPortraitTexList.names = btlResultPortraitTexNames;
                btlResultPortraitTexList.count = 5;
                btlSpellPortraitStep++;
                btlSpellPortraitIndex = 0;
            }
            break;
        case 2:
            if (btlSpellPortraitIndex < 5) {
                BtlTexList list;

                list.names = &btlResultPortraitTexNames[btlSpellPortraitIndex];
                list.count = 1;
                ((s32 (*)(BtlTexList *)) * (s32 *)njLoadTextureSlot)(&list);
                btlSpellPortraitIndex++;
            } else {
                btlSpellPortraitStep = 1;
                btlExitBank = PackEntryCopy(btlReadBuffer[0], 8);
                BattleFree(btlReadBuffer[0]);
                cast->state++;
            }
            break;
        }
        break;
    case 2:
        VoicePlayStream(btlSpellVoiceStreams[data->record - 1][btlVictoryVariant]);
        cast->state++;
        break;
    case 3: {
        u8 status[4];

        ((s32 (*)(s32, u8 *)) * (s32 *)sdGetStatusSlot)(0x7D, status);
        if (status[0] == 1 || status[0] == 2) {
            cast->state = 0;
        }
        break;
    }
    }
}

#define WORK(shot) ((Work *)(shot)->actor->work)

/* The camera of a victory: from where it is to a view of the winner from the
 * side they face, in the time of their pose; then it goes on turning slowly. */
void BtlCamProcCircleBehind(BattleCamera *camera, CameraShot *shot) {
    NJS_VECTOR spot;
    f32 t;
    f32 ease;
    f32 rest;
    f32 wave;
    f32 length;
    f32 blend;

    if (shot->step == 0) {
        spot = shot->actor->position;
        spot.x += njSin(shot->actor->angle) * 10.0f;
        spot.z += njCos(shot->actor->angle) * 10.0f;
        t = shot->actor->frame < WORK(shot)->frames ? shot->actor->frame / WORK(shot)->frames : 1.0f;
        ease = njSin((s32)(t * 16384.0f));
        rest = 1.0f - ease;
        length = njSqrt(spot.x * spot.x + spot.z * spot.z) * 0.002f * 2048.0f;
        camera->pitch = (s32)(15872.0f - length) * ease + camera->fromPitch * rest;
        if (camera->fromRoll < 0x8000) {
            camera->roll = ease * 0.0f + camera->fromRoll * rest;
        } else {
            camera->roll = ease * 65536.0f + camera->fromRoll * rest;
        }
        rest = rest * (rest * rest);
        ease = 1.0f - rest;
        camera->target.x = spot.x * ease + camera->fromTarget.x * rest;
        camera->target.y = 100.0f * ease + camera->fromTarget.y * rest;
        camera->target.z = spot.z * ease + camera->fromTarget.z * rest;
        wave = njCos((s32)(t * 16384.0f));
        blend = 1.0f - wave;
        camera->distance = 320.0f * blend + camera->fromDistance * wave;
        wave = (njCos((s32)(t * 24576.0f)) + njCos(0x2000)) / (njCos(0x2000) + 1.0f);
        blend = 1.0f - wave;
        if (btlCameraFacingYaw & 1) {
            camera->yaw = camera->fromYaw + (((btlCameraFacingYaw - camera->fromYaw) & 0xFFFF) * blend);
        } else {
            camera->yaw = camera->fromYaw - (((camera->fromYaw - btlCameraFacingYaw) & 0xFFFF) * blend);
        }
        if (t >= 1.0f) {
            shot->step++;
        }
    } else if (btlCameraFacingYaw & 1) {
        camera->yaw += 8;
    } else {
        camera->yaw -= 8;
    }
}
