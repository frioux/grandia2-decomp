#include "common.h"

extern s32 D_0023B184;
extern s32 D_0023B188;

void func_002238F8(s32 arg0) {
    void *temp_v0;
    void *temp_v1;
    *((u8 *) ((arg0 * 8) + D_0023B188)) = 0;
    temp_v0 = D_0023B184 + (arg0 * 0x18);
    *((f32 *) (((u8 *) temp_v0) + 0xC)) = -8000.0f;
    temp_v1 = temp_v0 + 0xC;
    *((f32 *) (((u8 *) temp_v1) + 8)) = -8000.0f;
    *((f32 *) (((u8 *) temp_v1) + 4)) = -8000.0f;
    *((f32 *) (((u8 *) temp_v0) + 0)) = (f32) (*((f32 *) (((u8 *) temp_v0) + 0xC)));
    *((f32 *) (((u8 *) temp_v0) + 4)) = (f32) (*((f32 *) (((u8 *) temp_v1) + 4)));
    *((f32 *) (((u8 *) temp_v0) + 8)) = (f32) (*((f32 *) (((u8 *) temp_v1) + 8)));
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

extern S23B18C *D_0023B18C;
extern f32 D_0023B1AC;
extern S223830Cam *func_00212DB8(void);
extern f32 OccRandSpread(f32);
extern s32 func_00224278(Vec223958 *, f32 *);

void func_00223958(s32 i) {
    S23B18C *e = &D_0023B18C[i];
    S223830Cam *cam;
    Vec223958 pos;
    f32 ground[4];

    e->unk1 = 0;
    e->unk2 = 0;
    e->active = 1;
    e->unk3 = 4;
    cam = func_00212DB8();
    pos.x = cam->x + OccRandSpread(D_0023B1AC);
    pos.y = cam->y;
    pos.z = cam->z + OccRandSpread(D_0023B1AC);
    if (func_00224278(&pos, ground) == 1) {
        e->x = pos.x;
        e->y = ground[0] + 1.0f;
        e->z = pos.z;
    } else {
        e->active = 0;
    }
}
