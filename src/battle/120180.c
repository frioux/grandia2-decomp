#include "common.h"
#include "slots.h"

extern s32 EnvLightAlloc(s32);
extern void EnvLightFree(s32);
extern void EnvLightSetPosition(s32, f32, f32, f32);
extern void EnvLightSetIntensity(s32, f32);
extern void EnvLightSetColor(s32, f32, f32, f32, f32);
extern void EnvLightSetRange(s32, f32, f32);

void FxHitFlashSlotUpdate(void *arg0) {
    f32 temp_f1;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    temp_v1 = (*(s32 *)((u8 *)(arg0) + 4));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((u8 *)(arg0) + 8)) = 0;
        temp_v0 = EnvLightAlloc(0x10000);
        (*(s32 *)((u8 *)(arg0) + 0xC)) = temp_v0;
        EnvLightSetPosition(temp_v0, (*(f32 *)((u8 *)(arg0) + 0x20)), (*(f32 *)((u8 *)(arg0) + 0x24)), (*(f32 *)((u8 *)(arg0) + 0x28)));
        EnvLightSetColor((*(s32 *)((u8 *)(arg0) + 0xC)), 1.0f, 0.2f, 1.5f, 2.0f);
        EnvLightSetRange((*(s32 *)((u8 *)(arg0) + 0xC)), 128.0f, 256.0f);
        (*(s32 *)((u8 *)(arg0) + 4)) = (s32) ((*(s32 *)((u8 *)(arg0) + 4)) + 1);
    case 1:
        temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 8)) + 1;
        (*(s32 *)((u8 *)(arg0) + 8)) = temp_v1_2;
        if (temp_v1_2 < 0x34) {
            temp_f1 = 1.0f - ((f32) temp_v1_2 / 52.0f);
            (*(f32 *)((u8 *)(arg0) + 0x14)) = temp_f1;
            EnvLightSetIntensity((*(s32 *)((u8 *)(arg0) + 0xC)), temp_f1);
            return;
        }
        EnvLightFree((*(s32 *)((u8 *)(arg0) + 0xC)));
        (*(s32 *)((u8 *)(arg0) + 0)) = 0;
        return;
    }
}

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} Unk10F748Sub;

typedef struct {
    u32 flags;
    u8 pad4[4];
    f32 x, y, z;
    u8 pad14[4];
    s32 unk18;
    u8 pad1C[4];
    f32 sx, sy, sz;
    Unk10F748Sub *sub;
} Unk10F748;

typedef struct {
    u8 pad0[0x14];
    f32 t;
    s32 unk18;
    s32 unk1C;
    f32 x, y, z;
} Unk16D2C8;

extern Unk10F748 *fxHitFlashModel;
extern Unk10F748 *fxHitFlashTexList;

void FxHitFlashSlotDraw(Unk16D2C8 *e) {
    f32 t = e->t;
    f32 inv;
    f32 half;
    Unk10F748 *o;
    if (t > 0.0f) {
        inv = 2.0f - (t * t);
        half = (t / inv) * 0.5f;
        ((s32 (*)(Unk10F748 *)) *(s32 *)njSetTextureSlot)(fxHitFlashTexList);
        o = fxHitFlashModel;
        o->x = e->x;
        o->unk18 = e->unk18;
        o->y = e->y;
        o->z = e->z;
        o->sz = inv;
        o->sy = inv;
        o->sx = inv;
        ((s32 (*)(f32, f32, f32)) *(s32 *)njCnkSetGaMultiAmbientSlot)(half, half, half);
        ((void (*)(s32)) *(s32 *)njCnkSetGaMultiLightNumSlot)(0);
        ((void (*)(void)) *(s32 *)njCnkSetGaMultiLightMatricesSlot)();
        ((void (*)(Unk10F748 *)) *(s32 *)njCnkGaMultiDrawObjectSlot)(fxHitFlashModel);
    }
}

typedef struct {
    s32 state;
    u8 unk4[0x28];
} Slot;

typedef struct {
    u8 pad0[0x2C];
    void *object;
} Model001203A0;

extern Slot fxHitSlots[];
extern Model001203A0 *fxHitRingModel;
extern void ModelTreeScrollUv(void *, s16, s16);
extern void FxHitRingSlotUpdate(Slot *);
extern void FxHitSparksSlotUpdate(Slot *);

/* Runs the effects in the twelve slots; the textures the two kinds share are
 * scrolled once a frame. */
void FxHitUpdate(void) {
    Slot *slot = fxHitSlots;
    s32 scrolledModel = 0;
    s32 scrolledOther = 0;
    s32 i;

    for (i = 0; i < 12; i++, slot++) {
        if (slot->state != 0) {
            switch (slot->state) {
            case 1:
                FxHitRingSlotUpdate(slot);
                if (!scrolledModel) {
                    ModelTreeScrollUv(fxHitRingModel->object, 0, -4);
                    scrolledModel = 1;
                }
                break;
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                FxHitSparksSlotUpdate(slot);
                break;
            case 3:
                FxHitFlashSlotUpdate(slot);
                if (!scrolledOther) {
                    ModelTreeScrollUv(fxHitFlashModel, 0, 0x10);
                    scrolledOther = 1;
                }
                break;
            default:
                slot->state = 0;
                break;
            }
        }
    }
}
