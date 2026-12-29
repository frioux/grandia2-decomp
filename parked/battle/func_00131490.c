/* Parked: score about 1000 to 1300. Effect texture lists; the copy loop is shaped differently. */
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
extern s32 btlStartMode;
extern void *D_00161878;

typedef struct  {
    u8 pad0[0xB8];
    s32 *main;
    s32 *lists[64];
} Given131490;
extern Given131490 *D_00161804[];
extern s32 *D_0016F558;
extern u32 *D_0016F560[64];
extern s32 ArchiveRead(s32, s32, void *);
extern void *PackEntry(void *, s32);
extern u32 *func_0010F748();
extern void func_0010F878(void *, u32 *);

void EffectTexturesLoad(void) {
    void *entry;
    u32 *list;
    u32 *shared;
    s32 i;
    if (btlStartMode == 0) {
        if (ArchiveRead(2, 0xE, D_00161878) == 0) {
            return;
        }
        entry = PackEntry(D_00161878, 1);
        D_0016F558 = (s32 *) func_0010F748(&entry);
        shared = func_0010F748(&entry, 0);
        D_0016F560[0] = (s32 *) shared;
        *shared &= 0xFFFFFFF8;
        for (i = 1; i < 0x40; i++) {
            entry = PackEntry(D_00161878, i);
            if (entry != D_00161878) {
                list = func_0010F748(&entry);
                D_0016F560[i] = (s32 *) list;
                *list &= 0xFFFFFFF8;
            } else {
                D_0016F560[i] = D_0016F560[0];
            }
        }
        func_0010F878(D_00161878, (u32 *) D_0016F558);
    } else {
        D_0016F558 = D_00161804[0]->main;
        for (i = 0; i < 0x40; i++) {
            D_0016F560[i] = D_00161804[0]->lists[i];
            if (D_00161804[0]->lists[i] == 0) {
                D_0016F560[i] = D_00161804[0]->lists[1];
            }
            *D_0016F560[i] &= 0xFFFFFFF8;
        }
    }
}
