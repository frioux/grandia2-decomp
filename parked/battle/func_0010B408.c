/* Parked: score 640 (740 with levers). Colour to hue, saturation and value; register copies differ. */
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

void func_0010B408(u32 colour, s32 *hue, f32 *saturation, f32 *value) {
    s32 r = colour & 0xFF;
    u32 g = (colour >> 8) & 0xFF;
    u32 b = (colour >> 16) & 0xFF;
    s32 high;
    s32 delta;
    f32 h;
    high = (g < b) ? (b) : (g);
    high = (high < r) ? (r) : (high);
    delta = high - ((r < ((s32) ((b < g) ? (b) : (g)))) ? (r) : ((s32) ((b < g) ? (b) : (g))));
    *value = ((f32) high) / 255.0f;
    if ((high == 0) || (delta == 0)) {
        *saturation = 0.0f;
        *hue = 0;
        return;
    }
    *saturation = ((f32) delta) / ((f32) high);
    if (b == high) {
        h = ((f32) ((u16) (g - r))) / ((f32) delta);
    } else
        if (g == high) {
        do {
            h = (((f32) ((s32) (r - b))) / ((f32) delta)) + 2.0f;
        }
        while (0);
    } else
        if (r == high) {
        h = (((f32) ((s32) (b - g))) / ((f32) delta)) + 4.0f;
    }
    *hue = ((s32) (h * 10922.6669921875f)) & 0xFFFF;
}
