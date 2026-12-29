#include "common.h"

extern s32 gFldRainDrops;
extern s32 gFldRainDropFlags;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} S2238F8_temp_v0;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    f32 unk8;
} S2238F8_temp_v1;

void FldRainDropKill(s32 arg0) {
    S2238F8_temp_v0 *temp_v0;
    S2238F8_temp_v1 *temp_v1;
    *((u8 *) ((arg0 * 8) + gFldRainDropFlags)) = 0;
    temp_v0 = gFldRainDrops + (arg0 * 0x18);
    temp_v0->unkC = -8000.0f;
    temp_v1 = (u8 *) temp_v0 + 0xC;
    temp_v1->unk8 = -8000.0f;
    temp_v1->unk4 = -8000.0f;
    temp_v0->unk0 = (f32) (temp_v0->unkC);
    temp_v0->unk4 = (f32) (temp_v1->unk4);
    temp_v0->unk8 = (f32) (temp_v1->unk8);
}

typedef struct {
    u8 active;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    f32 x;
    f32 y;
    f32 z;
} S23B18C;

typedef struct {
    u8 pad0[0x44];
    f32 x;
    f32 y;
    f32 z;
} S223830Cam;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec223958;

extern S23B18C *gFldRainSplashes;
extern f32 gFldRainSpread;
extern S223830Cam *CamGet(void);
extern f32 OccRandSpread(f32);
extern s32 FldRainGroundHeight(Vec223958 *, f32 *);

void FldRainSplashSpawn(s32 i) {
    S23B18C *e = &gFldRainSplashes[i];
    S223830Cam *cam;
    Vec223958 pos;
    f32 ground[4];

    e->unk1 = 0;
    e->unk2 = 0;
    e->active = 1;
    e->unk3 = 4;
    cam = CamGet();
    pos.x = cam->x + OccRandSpread(gFldRainSpread);
    pos.y = cam->y;
    pos.z = cam->z + OccRandSpread(gFldRainSpread);
    if (FldRainGroundHeight(&pos, ground) == 1) {
        e->x = pos.x;
        e->y = ground[0] + 1.0f;
        e->z = pos.z;
    } else {
        e->active = 0;
    }
}
