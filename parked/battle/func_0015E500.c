/* Parked: score 2990, same size. A magic circle effect; float registers, a shared 1.0 constant. */
#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u32 flags;
    u8 unk4[4];
    Vec3 position;
    u8 unk14[4];
    s32 angle;
    u8 unk1C[8];
    f32 scale;
} Model;

typedef struct {
    s32 index;
    u8 unk4[0x4C];
    s32 state;
    s32 step;
    u8 unk58[0x28];
    Vec3 position;
    u8 unk8C[0x34];
    s32 unkC0;
    u8 unkC4[4];
    f32 unkC8;
} Actor;

typedef struct {
    s32 state;
    s32 step;
    s32 time;
    f32 fade;
    s32 angle;
    s32 counter;
    u8 unk18[4];
    Vec3 particles[32];
    s32 timer;
    s32 next;
    Model *model;
    void *data;
    f32 scale;
    u8 image[0xC];
    void *source;
    s32 unk1C0;
} Circle;

extern s32 btlPhase;
extern void *btlReadBuffer;
extern void UnitEffectSetState(s32, s32);
extern s32 BtlCaptionIsClosed(void);
extern s32 ArchiveReadAsync(s32, s32, s32);
extern void *PackEntry(void *, s32);
extern void *BtlChunkUnpackAlloc(void **);
extern void BtlTexListLoadPack(void *, void *);
extern void BattleFree(void *);
extern void SePlay(s32, void *);
extern void ModelTreeScrollUv(Model *, s32, s32);


static inline void Destroy(Circle *circle) {
    circle->state = 0;
    if (circle->model != 0) {
        (*(void (**)(void *))njReleaseTextureSlot)(circle->data);
        BattleFree(circle->model);
        BattleFree(circle->data);
        circle->model = 0;
    }
}

void UnitEffectUpdate(Circle *circle, Actor *actor) {
    u8 image[0x30];
    void *cursor;
    u32 *buffer;
    Model *model;
    f32 t;
    f32 g;
    s32 i;

    switch (circle->state) {
        case 1:
            if (actor->unkC0 < 2 || btlPhase != 0x80) {
                UnitEffectSetState(actor->index, 5);
            }
            if (circle->fade < 1.0f) {
                circle->fade += 0.0625f;
            }
            circle->counter++;
            if (circle->counter >= 0x60) {
                circle->counter = 0;
            }
            break;
        case 2:
            if (circle->fade < 1.0f) {
                circle->fade += 0.0625f;
            }
            if (circle->step < 2) {
                circle->counter++;
                if (circle->counter >= 0x60) {
                    circle->counter = 0;
                }
                if (!BtlCaptionIsClosed()) {
                    return;
                }
                switch (circle->step) {
                    case 0:
                        buffer = (*(u32 *(**)(s32))memAllocSlot)(0x80000);
                        *buffer = 0;
                        (*(void (**)(u8 *, u32 *, s32, s32, s32))njSetTextureInfoSlot)(image, buffer, 0x902, 0x200, 0x200);
                        circle->unk1C0 = 1;
                        circle->source = circle->image;
                        (*(s32 (**)(void *, u8 *, s32, s32))njSetTextureNameSlot)(circle->image, image, 0x110, 0x40800000);
                        (*(s32 (**)(void *))njLoadTextureSlot)(&circle->source);
                        (*(void (**)(u32 *))memFreeSlot)(buffer);
                        circle->step++;
                    case 1:
                        if (ArchiveReadAsync(2, 2, 0)) {
                            cursor = PackEntry(btlReadBuffer, 0);
                            circle->data = BtlChunkUnpackAlloc(&cursor);
                            model = BtlChunkUnpackAlloc(&cursor);
                            model->position.x = actor->position.x;
                            model->position.y = 0;
                            model->flags &= ~7;
                            model->position.z = actor->position.z;
                            circle->model = model;
                            model->scale = 0;
                            BtlTexListLoadPack(btlReadBuffer, circle->data);
                            circle->time = 0;
                            BattleFree(btlReadBuffer);
                            circle->step++;
                            SePlay(0x1C, 0);
                            actor->step = 0;
                            actor->state++;
                            (*(s32 (**)(void *))njReleaseTextureSlot)(&circle->source);
                        }
                        break;
                }
            } else {
                if (circle->counter > 0) {
 circle->counter += 2;
 } else {
 circle->counter -= 2;
 }
                if ((u32)circle->counter >= 0x60) {
                    circle->counter = 0;
                }
                if (circle->time >= 9) {
                    t = circle->time - 8;
                    if (t <= 16.0f) {
                        g = t * 0.0625f;
                        circle->scale = g * g * 0.5f;
                    } else if (t <= 32.0f) {
                        g = (32.0f - t) * 0.0625f;
                        circle->scale = 1.0f - g * g * 0.5f;
                    }
                    if (t <= 24.0f) {
                        g = t * (1.0f / 24.0f);
                        circle->model->scale = g * g * 0.5f;
                    } else if (t <= 48.0f) {
                        g = (48.0f - t) * (1.0f / 24.0f);
                        circle->model->scale = 1.0f - g * g * 0.5f;
                    }
                }
                if (circle->counter == 0 && circle->time >= 0x38) {
                    UnitEffectSetState(actor->index, 3);
                }
            }
            break;
        case 3:
            if (circle->fade < 1.0f) {
                circle->fade += 0.0625f;
            }
            break;
        case 4:
            if (circle->time < 0x19) {
                if (circle->time == 0x18) {
                    circle->fade = 0.0f;
                } else {
                    g = njCos(circle->time * (65536.0f / 48.0f));
                    t = circle->time * (1.0f / 24.0f);
                    circle->scale = g * 0.5f + 0.5f;
                    circle->model->scale = t * t + 1.0f;
                }
            }
            if (circle->time >= 0x11) {
                if (circle->time < 0x28) {
                    circle->fade = njCos((circle->time - 0x10) * (65536.0f / 48.0f)) * 0.5f + 0.5f;
                } else {
                    circle->fade = 0.0f;
                }
            }
            if (circle->time >= 0x40) {
                Destroy(circle);
                return;
            }
            break;
        case 5:
            circle->fade -= 0.0625f;
            if (circle->fade < 0.0f) {
                circle->fade = 0.0f;
            }
            if (circle->time >= 0x80) {
                Destroy(circle);
                return;
            }
            break;
    }
    circle->angle -= 65536.0f / 384.0f;
    if (circle->scale > 0.0f) {
        circle->model->angle -= 65536.0f / 96.0f;
        ModelTreeScrollUv(circle->model, -5, 0);
    }
    if (circle->state != 4 && circle->state != 5) {
        if (12.0f * actor->unkC8 + 4.0f <= circle->timer) {
            circle->particles[circle->next].x = (syRand() * (1.0f / 32768.0f) - 0.5f) * 128.0f + actor->position.x;
            circle->particles[circle->next].y = 0.0f;
            circle->particles[circle->next].z = (syRand() * (1.0f / 32768.0f) - 0.5f) * 128.0f + actor->position.z;
            circle->next++;
            if (circle->next >= 0x20) {
                circle->next = 0;
            }
            circle->timer = 0;
        }
    }
    if (circle->state == 1 || circle->state == 5) {
        for (i = 0; i < 32; i++) {
            circle->particles[i].y += 2.5f;
        }
        circle->timer = circle->timer + 1.0f;
    } else {
        for (i = 0; i < 32; i++) {
            circle->particles[i].y += 5.0f;
        }
        circle->timer = circle->timer + 2.0f;
    }
    circle->time++;
}
