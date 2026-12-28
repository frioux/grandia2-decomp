/* Parked: score 460. A thrown weapon attack (state machine with the flying model); the motion reset and two struct copies use other registers. */
#include "common.h"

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
    s32 unk2C;
    s32 unk30;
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
    s32 motion;
    s32 flags;
    s32 frames;
    void *object;
    s32 running;
} Work;

typedef struct {
    s32 kind;
    u8 unk4[0x24];
    s32 key;
    u8 unk2C[0xC];
    void *motion;
    u8 unk3C[0x34];
    s32 motionFlags;
} Data;

typedef struct {
    u32 unk0;
    u32 frames;
} Motion;

typedef struct {
    s32 index;
    u8 unk4[8];
    f32 alpha;
    u8 unk10[0x10];
    void *keys;
    u8 unk24[4];
    s32 unk30;
    s32 unk2C;
    Motion *motion;
    s32 unk34;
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

extern Unit D_00161B18[];
extern s32 D_00161818;
extern s32 D_00165678;
extern s32 D_001661AC;
extern Arena D_001656E8;
extern s32 D_00170904;
extern void MusicPlayStream(s32);
extern void func_0012F5B8(s32);
extern void *func_0010F410(s32);
extern void func_0014FCA0(Actor *);
extern void func_0014FE08(Actor *);
extern f32 func_0010C130(Actor *, s32, s32);
extern void CameraStart(s32, s32, void *, void (*)(void));
extern void func_00150140(void);
extern void func_0014FB58(void);
extern void func_0014FAB8(void);
extern void func_0014FC00(void);
extern void VoicePlayStored(void);
extern void func_00147D30(s32);
extern Point *UnitPartPosition(s32, s32);
extern s32 KeyListFind(Actor *, s32, s32 *);
extern Model *func_0010DB10(void *, s32 *);
extern void func_0010D8F0(Actor *, Point *, s32);
extern void func_0011BA80(Actor *, s32, s32);

#define SQRT (*(f32 (**)(f32))0x100A4C)
#define ATAN2 (*(f32 (**)(f32, f32))0x10190C)
#define SIN (*(f32 (**)(s32))0x100A44)
#define COS (*(f32 (**)(s32))0x100598)
#define ANGLE(x, z) ((s32)((double)ATAN2(x, z) * 65536.0 / 6.283185307179586))

static inline void SetMotion(Actor *actor, Motion *motion, s32 flags, f32 start) {
    u32 frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    frames = motion->frames;
    actor->unk34 = flags;
    actor->motion = motion;
    actor->last = start;
    actor->frame = start;
    actor->unk30 = flags;
    actor->end = (f32)frames - 1.0f;
}

#define RESET_MODEL(model)                                              \
    model.unk14 = model.unk18 = model.unk1C = 0; \
    model.flags &= ~7; \
    model.scaleX = model.scaleY = model.scaleZ = 1.0f; \
    model.unk8 = model.unkC = model.unk10 = 0.0f; \
    model.unk30 = 0

void func_0014F208(Actor *actor) {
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
                    if (D_00165678 == 0) {
                        MusicPlayStream(0x296);
                    } else {
                        MusicPlayStream(0x297);
                    }
                    {
                        Motion *m = data->motion;
                        s32 flags = data->motionFlags;

                        SetMotion(actor, m, flags, 0.0f);
                    }
                    actor->alpha = 1.0f;
                    actor->angle = (D_001661AC + 0x6000) & 0xFFFF;
                    func_0012F5B8(actor->index);
                    {
                        Work *made = func_0010F410(0x14);

                        actor->work = made;
                        work = made;
                        if (data->kind == 1) {
                            Thrown *thrown = func_0010F410(0x44);

                            thrown->state = 0;
                            work->object = thrown;
                        } else if (data->kind == 3) {
                            work->object = func_0010F410(8);
                        } else if (data->kind == 5) {
                            Tossed *tossed = func_0010F410(0x4C);

                            tossed->state = 0;
                            work->object = tossed;
                        }
                        made->running = 1;
                    }
                    actor->step++;
                case 1:
                    func_0014FCA0(actor);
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
                    {
                        Motion *m = (Motion *)work->motion;
                        s32 flags = work->flags;

                        SetMotion(actor, m, flags, 0.0f);
                    }
                    actor->unk34 = 0;
                    actor->unk2C = 0;
                    actor->last = actor->end;
                    work->frames = (s32)func_0010C130(actor, 1, 0);
                    if (data->kind == 1) {
                        *(s32 *)work->object = 1;
                    } else if (data->kind == 3) {
                        actor->draw = func_0014FB58;
                    } else if (data->kind == 5) {
                        *(s32 *)work->object = 1;
                    }
                    CameraStart(0, 0, actor, func_00150140);
                    work->running = 1;
                    actor->time = 0;
                    D_00170904 = 1;
                    actor->step++;
                case 1:
                    func_0014FE08(actor);
                    if (work->running == 0) {
                        VoicePlayStored();
                        actor->step++;
                    }
                    break;
                case 2:
                    if ((actor->time >= 9 && (D_00161818 & 4)) || (f32)work->frames <= actor->frame) {
                        func_00147D30(actor->index);
                        actor->step = 0;
                        actor->state++;
                    }
                    break;
            }
            break;
        case 2:
            unit = D_00161B18;
            pos = UnitPartPosition(actor->index, 1);
            limit = SQRT((D_001656E8.x - pos->x) * (D_001656E8.x - pos->x) + (D_001656E8.z - pos->z) * (D_001656E8.z - pos->z)) - 200.0f;
            angle = ANGLE(D_001656E8.x - pos->x, D_001656E8.z - pos->z) - 0x2000;
            for (i = 0; i < 4; i++, unit++) {
                if (unit->hp >= 0x40 && i != actor->index) {
                    if (limit < SQRT((unit->x - pos->x) * (unit->x - pos->x) + (unit->z - pos->z) * (unit->z - pos->z))
                        && ((ANGLE(unit->x - pos->x, unit->z - pos->z) - angle) & 0xFFFF) < 0x4000) {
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

        if (thrown->state == 1 && KeyListFind(actor, 3, 0)) {
            key = data->key;
            thrown->model = *func_0010DB10(actor->keys, &key);
            RESET_MODEL(thrown->model);
            point.x = point.y = point.z = 0.0f;
            point.key = data->key;
            func_0010D8F0(actor, &point, 1);
            thrown->x = point.x;
            thrown->y = point.y;
            thrown->z = point.z;
            func_0011BA80(actor, data->key, 0);
            thrown->state = 2;
            actor->draw = func_0014FAB8;
        }
    } else if (data->kind == 5) {
        Tossed *tossed = work->object;

        switch (tossed->state) {
            case 1:
            if (KeyListFind(actor, 3, 0)) {
                key2 = data->key;
                tossed->model = *func_0010DB10(actor->keys, &key2);
                RESET_MODEL(tossed->model);
                point.x = point.y = point.z = 0.0f;
                point.key = data->key;
                func_0010D8F0(actor, &point, 1);
                tossed->x = point.x;
                tossed->y = point.y + 50.0f;
                tossed->z = point.z;
                tossed->state = 2;
                tossed->rise = 18.5f;
                tossed->spin = 0;
                actor->draw = func_0014FC00;
            }
            break;
            case 2:
            tossed->x += SIN(actor->angle - 0x4000) * 0.5f;
            tossed->z += COS(actor->angle - 0x4000) * 0.5f;
            tossed->y += tossed->rise;
            tossed->rise -= 0.5f;
            tossed->spin -= 0x900;
            if (KeyListFind(actor, 3, 0)) {
                actor->draw = 0;
                tossed->state = 0;
            }
            break;
        }
    }
}
