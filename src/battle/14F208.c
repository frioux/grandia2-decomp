#include "common.h"
#include "btl_motion.h"
#include "slots.h"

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
    s32 index;
    u8 unk4[8];
    f32 alpha;
    u8 unk10[0x10];
    void *keys;
    u8 unk24[4];
    Motion *motion;
    Motion *shape;
    void *events;
    void *nextEvents;
    f32 frame;
    u8 unk3C[4];
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 time;
    s32 state;
    s32 step;
    u8 unk58[0x50];
    s32 angle;
    u8 unkAC[0x58];
    void (*draw)(void);
    u8 unk108[0x10];
    Work *work;
    u8 unk11C[4];
    Data *data;
} Actor;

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
    u8 unk0[0x20];
    f32 x;
    f32 y;
    f32 z;
} Arena;

extern Unit btlUnits[];
extern s32 btlPadPressed;
extern s32 btlVictoryVariant;
extern s32 btlCameraFacingYaw;
extern Arena btlCameraShot;
extern s32 btlSpellPortraitStep;
extern void MusicPlayStream(s32);
extern void FxTraceStopAll(s32);
extern void *BattleAlloc(s32);
extern void VictoryMotionLoad(Actor *);
extern void ResultPortraitLoad(Actor *);
extern f32 BtlMotionKeyTime(Actor *, s32, s32);
extern void CameraStart(s32, s32, void *, void (*)(void));
extern void BtlCamProcCircleBehind(void);
extern void VictoryPropDraw(void);
extern void VictoryThrownDraw(void);
extern void VictoryTossedDraw(void);
extern void VoicePlayStored(void);
extern void ResultOpen(s32);
extern Point *UnitPartPosition(s32, s32);
extern s32 BtlMotionEventFind(Actor *, s32, s32 *);
extern Model *ModelNodeGet(void *, s32 *);
extern void BtlUnitCalcModelPoints(Actor *, Point *, s32);
extern void BtlUnitPartDispSet(Actor *, s32, s32);

#define ANGLE(x, z) ((s32)((double)atan2f(x, z) * 65536.0 / 6.283184))

#define RESET_MODEL(model)                                                                                             \
    model.events = 0;                                                                                                  \
    model.flags &= ~7;                                                                                                 \
    model.unk8 = model.unkC = model.unk10 = 0.0f;                                                                      \
    model.unk14 = model.unk18 = model.unk1C = 0;                                                                       \
    model.scaleX = model.scaleY = model.scaleZ = 1.0f

void ActionPartyVictory(Actor *actor) {
    Data *data = actor->data;
    Work *work = actor->work;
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
            actor->alpha = 1.0f;
            actor->angle = (btlCameraFacingYaw + 0x6000) & 0xFFFF;
            FxTraceStopAll(actor->index);
            {
                Work *made = BattleAlloc(0x14);

                actor->work = made;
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
        unit = btlUnits;
        pos = UnitPartPosition(actor->index, 1);
        limit = njSqrt((btlCameraShot.x - pos->x) * (btlCameraShot.x - pos->x) +
                       (btlCameraShot.z - pos->z) * (btlCameraShot.z - pos->z)) -
                200.0f;
        angle = ANGLE(btlCameraShot.x - pos->x, btlCameraShot.z - pos->z) - 0x2000;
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
            thrown->model = *ModelNodeGet(actor->keys, &key);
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
                tossed->model = *ModelNodeGet(actor->keys, &key2);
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
