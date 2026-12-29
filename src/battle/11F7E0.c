#include "common.h"
#include "slots.h"

extern s32 EnvLightAlloc(s32);
extern void EnvLightFree(s32);
extern void EnvLightSetPosition(s32, f32, f32, f32);
extern void EnvLightSetIntensity(s32, f32);
extern void EnvLightSetColor(s32, f32, f32, f32, f32);
extern void EnvLightSetRange(s32, f32, f32);

void FxHitRingSlotUpdate(void *arg0) {
    f32 temp_f0;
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
        EnvLightSetColor((*(s32 *)((u8 *)(arg0) + 0xC)), 1.0f, 5.0f, 0.2f, -0.2f);
        EnvLightSetRange((*(s32 *)((u8 *)(arg0) + 0xC)), 128.0f, 256.0f);
        (*(f32 *)((u8 *)(arg0) + 0x20)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x20)) + ((((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * 40.0f));
        (*(f32 *)((u8 *)(arg0) + 0x24)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x24)) + ((((f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f) - 0.5f) * 40.0f));
        temp_f0 = (f32) (*(s32 (**)())syRandSlot)() * 0.000030517578f;
        (*(s32 *)((u8 *)(arg0) + 4)) = (s32) ((*(s32 *)((u8 *)(arg0) + 4)) + 1);
        (*(f32 *)((u8 *)(arg0) + 0x28)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x28)) + ((temp_f0 - 0.5f) * 40.0f));
    case 1:
        temp_v1_2 = (*(s32 *)((u8 *)(arg0) + 8)) + 1;
        (*(s32 *)((u8 *)(arg0) + 8)) = temp_v1_2;
        if (temp_v1_2 < 0x2A) {
            temp_f1 = 1.0f - ((f32) temp_v1_2 * 0.023809524f);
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

extern Unk10F748 *fxHitRingModel;
extern Unk10F748 *fxHitRingTexList;

void FxHitRingSlotDraw(Unk16D2C8 *e) {
    f32 t = e->t;
    f32 inv;
    f32 half;
    Unk10F748 *o;
    {
        inv = 2.0f - t;
        half = (t / inv) * 0.5f;
        ((s32 (*)(Unk10F748 *)) *(s32 *)njSetTextureSlot)(fxHitRingTexList);
        o = fxHitRingModel;
        o->x = e->x;
        o->unk18 = e->unk18;
        o->y = e->y;
        {
            s32 v = e->unk1C;
            Unk10F748Sub *sub = o->sub;
            sub->unk1C = v;
        }
        o->z = e->z;
        o->sz = inv;
        o->sy = inv;
        o->sx = inv;
        ((s32 (*)(f32, f32, f32)) *(s32 *)njCnkSetGaMultiAmbientSlot)(half, half, half);
        ((void (*)(s32)) *(s32 *)njCnkSetGaMultiLightNumSlot)(0);
        ((void (*)(void)) *(s32 *)njCnkSetGaMultiLightMatricesSlot)();
        ((void (*)(Unk10F748 *)) *(s32 *)njCnkGaMultiDrawObjectSlot)(fxHitRingModel);
    }
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 size;
    f32 vx;
    f32 vy;
    f32 vz;
    s32 angle;
    s32 spin;
} Spark0011FAC0;
typedef struct {
    s32 kind;
    s32 state;
    s32 age;
    s32 padC;
    Spark0011FAC0 *sparks;
    u8 pad14[0xC];
    f32 x;
    f32 y;
    f32 z;
} Burst0011FAC0;
extern void *BattleAlloc(s32 size);
extern void BattleFree(void *memory);

#define RANDOM() (((s32 (*)(void))*(s32 *)syRandSlot)() * (1.0f / 32768.0f))

/* Throws a burst of sparks and fades it over 128 frames. */
void FxHitSparksSlotUpdate(Burst0011FAC0 *burst) {
    Spark0011FAC0 *spark;
    f32 rate;
    s32 i;
    switch (burst->state) {
    case 0:
            if (burst->kind == 2 || burst->kind == 5 || burst->kind == 7) {
            spark = (burst->sparks = BattleAlloc(16 * (sizeof(Spark0011FAC0))));
            for (i = 16; i > 0; i--, spark++) {
                spark->vx = (RANDOM() - 0.5f) * 6.0f;
                spark->vy = ((RANDOM() - 0.5f) * 6.0f) + 8.0f;
                spark->vz = (RANDOM() - 0.5f) * 6.0f;
                spark->size = RANDOM() + 1.0f;
                spark->angle = 0;
                spark->x = burst->x + (spark->vx * 8.0f);
                spark->y = (burst->y + (spark->vy * 2.0f)) - 30.0f;
                spark->z = burst->z + (spark->vz * 8.0f);
                spark->spin = (s32) ((RANDOM() - 0.5f) * 16384.0f);
            }
        } else {
            spark = (burst->sparks = BattleAlloc(12 * (sizeof(Spark0011FAC0))));
            for (i = 12; i > 0; i--, spark++) {
                spark->vx = (RANDOM() - 0.5f) * 3.0f;
                spark->vy = ((RANDOM() - 0.5f) * 3.0f) + 4.5f;
                spark->vz = (RANDOM() - 0.5f) * 3.0f;
                spark->size = (RANDOM() + 1.0f) * 0.6f;
                spark->angle = 0;
                spark->x = burst->x + (spark->vx * 8.0f);
                spark->y = (burst->y + (spark->vy * 2.0f)) - 30.0f;
                spark->z = burst->z + (spark->vz * 8.0f);
                spark->spin = (s32) ((RANDOM() - 0.5f) * 16384.0f);
            }
        }
            burst->age = 0;
            burst->state++;
    case 1:
            rate = ((f32) (0x80 - burst->age)) * 0.0078125f;
            spark = burst->sparks;
            if (burst->kind == 2 || burst->kind == 5 || burst->kind == 7) {
            for (i = 16; i > 0; i--, spark++) {
                spark->vy -= 0.2f;
                spark->x += spark->vx * rate;
                spark->y += spark->vy * rate;
                spark->z += spark->vz * rate;
                spark->angle += (s32) (((f32) spark->spin) * rate);
            }
        } else {
            for (i = 12; i > 0; i--, spark++) {
                spark->vy -= 0.1f;
                spark->x += spark->vx * rate;
                spark->y += spark->vy * rate;
                spark->z += spark->vz * rate;
                spark->angle += (s32) (((f32) spark->spin) * rate);
            }
        }
            if ((++burst->age) >= 0x80) {
            burst->kind = 0;
            BattleFree(burst->sparks);
        }
            break;
    }
}
