/* Parked: score 180. A camera shot; the first yaw branch keeps its mask and the unit base differs. */
#include "common.h"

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
    u8 pad5C[0x14];
    f32 height;
    u8 pad74[0xC];
    f32 position[3];
    u8 pad8C[0x1C];
    s32 facing;
    u8 padAC[0x14];
    s32 action;
    u8 padC4[4];
    f32 gauge;
    u8 padCC[0x254 - 0xCC];
} BattleUnit;
extern BattleUnit D_00161B18[];
extern u32 D_00164EC8;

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
extern CameraShot D_001656E8;
extern BattleCamera D_16D768;
extern Vec3f *UnitPartPosition(s32, s32);
extern void CameraStart(s32, s32, s32, s32);

void func_00147BB0(BattleCamera *camera, CameraShot *shot) {
    switch (shot->step) {
        case 0:
            do {
        }
        while (0);
        {
            Vec3f *at;
            s32 facing;
            camera->distance = 250.0f;
            at = UnitPartPosition(4, 1);
            camera->x = at->x;
            camera->pitch = 0x3E00;
            camera->y = at->y + (D_00161B18[4].height * 0.2f);
            camera->z = at->z;
            facing = D_00161B18[4].facing;
            if (((facing + 0x8000) & 0xFFFF) > 0x8000) {
                camera->yaw = (facing + 0x7800) & 0xFFFF;
            } else {
                camera->yaw = (facing - 0x7800) & 0xFFFF;
            }
            camera->roll = 0;
            shot->timer = 0;
            shot->step++;
        }
        case 1:
            camera->distance += 7.8125f;
            if (shot->timer >= 0x60) {
            camera->pitch = (((f32 (*)(s32)) (*((s32 *) 0x100598)))((shot->timer - 0x60) << 9) * 3584.0f) + 12288.0f;
        }
            if ((++shot->timer) >= 0x80) {
            CameraStart(1, 0x40, 0, 0);
        }
            break;
    }
}
