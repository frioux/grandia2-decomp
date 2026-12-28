/* Parked: score 45, same size. A few registers and the order of the colour stores differ. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} SdPlayRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    f32 position[3];
} SdPlayAtRequest;
typedef struct  {
    s32 handle;
    s32 volume;
    s32 time;
} SdVolumeRequest;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
} SdStreamRequest;
typedef struct  {
    s32 unk0;
    s32 bank;
    void *data;
    s32 unkC;
} SdBankRequest;
typedef struct  {
    u32 id;
    s32 gone;
    u8 pad8[0x40];
    s32 state;
    u8 pad4C[0xC];
    u32 target;
    u8 pad5C[0x24];
    f32 position[3];
    u8 pad8C[0x1C];
    s32 facing;
    u8 padAC[0x14];
    s32 action;
    u8 padC4[4];
    f32 gauge;
    u8 padCC[0x254 - 0xCC];
} BattleUnit;
extern BattleUnit btlUnits[];
extern u32 btlUnitMask;

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;
typedef struct BattleCamera BattleCamera;
typedef struct CameraShot CameraShot;
struct BattleCamera {
    s32 time;
    s32 duration;
    void (*shot)(BattleCamera *, CameraShot *);
    Vec3f from;
    Vec3f from_offset;
    s32 from_pitch;
    s32 from_yaw;
    s32 from_roll;
    f32 from_distance;
    f32 x;
    f32 y;
    f32 z;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    Vec3f smooth_offset;
    u8 pad68[0xC];
    s32 smooth_pitch;
    s32 smooth_yaw;
    s32 unk7C;
    f32 smooth_distance;
};
struct CameraShot {
    s32 kind;
    s32 timer;
    s32 step;
    BattleUnit *actor;
    s32 unk10;
    Vec3f target;
    Vec3f offset;
    s32 pitch;
    s32 yaw;
    s32 roll;
    f32 distance;
    s32 fov;
    f32 unk40;
    s32 view;
    s32 view_unit;
};
extern CameraShot btlCameraShot;
extern BattleCamera btlCamera;

typedef struct  {
    u8 unk0[0x24];
    void (*draw)(void);
} Effect;
typedef struct  {
    u8 unk0[8];
    s32 flags;
    f32 unkC;
    u8 unk10[0x74];
    f32 unk84;
    u8 unk88[0x1CC];
} Actor;
extern Effect btlEffects;
extern s32 D_00170938[12];
extern Actor D_00161B18_[12] asm("btlUnits");
extern void func_0015ED00(s32 i, Actor *actor);
extern void DrawViewSet(s32 a);

void func_0015E210(void) {
    s32 new_var;
    Effect *effect = &btlEffects;
    f32 colour[4];
    s32 i;
    do {
    }
    while (0);
    if (effect->draw != 0) {
        effect->draw++;
        effect->draw--;
        effect->draw();
    }
    (*((s32 (**)(void)) njFogDisableSlot))();
    for (i = 0; i < 12; i++) {
        if (0 != D_00170938[i]) {
            do {
            }
            while (0);
            new_var = D_00170938[i];
            if ((!(D_00161B18_[i].flags & 1)) || ((D_00161B18_[i].unkC > 0.0f) && (D_00161B18_[i].unk84 <= 0.0f))) {
                func_0015ED00(new_var, &D_00161B18_[i]);
            }
        }
    }
    colour[0] = colour[1] = colour[2] = colour[3] = 1.0f;
    (*((s32 (**)(f32 *)) njSetConstantMaterialSlot))(colour);
    (*((s32 (**)(s32, s32)) njColorBlendingModeSlot))(0, 8);
    (*((s32 (**)(s32, s32)) njColorBlendingModeSlot))(1, 6);
    DrawViewSet(0);
    (*((s32 (**)(void)) njFogEnableSlot))();
}
