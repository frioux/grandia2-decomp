/* Parked: score 220. Moves the pieces of a burst; two loop registers and the store order differ. */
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

typedef struct  {
    s32 unk0;
    s32 frame;
    f32 x;
    u8 padC[4];
    f32 z;
    f32 dx[8];
    f32 dz[8];
    struct Piece12CD08 *piece[8];
} Burst12CD08;
typedef struct Piece12CD08 {
    f32 alpha;
    u8 pad4[0xC];
    f32 x;
    u8 pad14[4];
    f32 z;
    s32 frame;
} Piece12CD08;
extern Burst12CD08 *ptclBtlDustGroups[];
extern void BattleFree(void *);

void PtclBtlDustRingUpdate(s32 index) {
    Burst12CD08 *burst = ptclBtlDustGroups[index];
    f32 reach;
    s32 i;
    reach = ((f32 (*)(s32)) (*((s32 *) 0x100A44)))((s32) (burst->frame * 682.6667f));
    for (i = 0; i < 8; i++) {
        Piece12CD08 *piece = burst->piece[i];
        if (piece != ((void *) 0)) {
            piece->x = (burst->dx[i] * reach) + burst->x;
            piece->frame = burst->frame;
            piece->alpha -= 0.041666668f;
            piece->z = burst->z + (burst->dz[i] * reach);
        }
    }
    if ((++burst->frame) >= 0x18) {
        for (i = 0; i < 8; i++) {
            if (burst->piece[i] != ((void *) 0)) {
                burst->piece[i]->alpha = 0.0f;
            }
        }
        BattleFree(ptclBtlDustGroups[index]);
        ptclBtlDustGroups[index] = (void *) 0;
    }
}
