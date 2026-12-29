/* Parked: score 260 (permuter). */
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
    f32 x;
    f32 z;
} Spot13D708;
typedef struct  {
    u8 pad0[0x90];
    Spot13D708 spots[5];
    s32 spot;
} Field13D708;
typedef struct  {
    u8 pad0[0x80];
    f32 position[3];
} Unit13D708;
typedef struct  {
    u8 pad0[8];
    s32 step;
    Unit13D708 *unit;
} Shot13D708;
typedef struct  {
    u8 pad0[0x34];
    f32 target[3];
    u8 pad40[0x14];
    f32 roll;
    f32 distance;
} View13D708;
extern Field13D708 *btlTargetMenu;

void BtlCmdMenuPointCamCb(View13D708 *view, Shot13D708 *shot) {
    float new_var;
    float new_var2;
    if (shot->step == 0) {
        Unit13D708 *unit = shot->unit;
        Spot13D708 *spot = &btlTargetMenu->spots[btlTargetMenu->spot];
        f32 *at = unit->position;
        f32 dx = unit->position[0] - spot->x;
        f32 dz = at[2] - spot->z;
        f32 distance = njSqrt((dx * dx) + (dz * dz));
        f32 k;
        view->roll = 0.0f;
        view->distance = (distance * 0.5f) + 640.0f;
        shot->step++;
        k = distance / 320.0f;
        view->target[0] = ((spot->x * (distance / 320.0f)) + at[0]) / ((distance / (new_var = 320.0f)) + 1.0f);
        view->target[1] = 100.0f;
        new_var2 = at[2];
        new_var2 = (new_var2 + (spot->z * k)) / ((distance / 320.0f) + 1.0f);
        view->target[2] = new_var2;
    }
}
