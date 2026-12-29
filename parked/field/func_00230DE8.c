/* score 180 - only the registers of the velocity array and object differ */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
} S249914;
typedef struct  {
    u8 pad0[0x24];
    f32 *position;
} S2498A4;
typedef struct  {
    s32 unk0;
    f32 x;
    f32 y;
} S249920;
extern S2498A4 *gLaneGameRunner;
extern s16 D_00249910;
extern s16 D_00249918;
extern s16 D_0024991A;
extern S249914 *D_00249914;
extern f32 D_00249920[3];
extern s16 gLaneGameRunnerDelay;
extern s16 gLaneGameLevel;
extern s16 D_0023B9A0[];
extern f32 RandScaleMiniGameDraw(f32);
extern f32 RandSpreadMiniGameDraw(f32);
extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

void func_00230DE8(void) {
    S249914 *obj;
    f32 *p;
    f32 range;
    f32 dx;
    f32 dy;
    f32 dz;
    if (gLaneGameLevel == 0) {
        return;
    }
    switch (D_00249918) {
        case 0: {
            if (D_0024991A > 0) {
                D_0024991A--;
                break;
            }
        }
            range = RandScaleMiniGameDraw(3.0f);
            D_00249914->y = 300.0f;
            D_00249914->x = 4360.0f;
            if (range < 1.0f) {
            D_00249914->z = 1000.0f;
        } else
            if (range < 2.0f) {
            D_00249914->z = 650.0f;
        } else {
            D_00249914->z = 300.0f;
        }
            D_00249920[0] = 0.0f;
            D_00249918 = 1;
            D_00249920[1] = -28.0f;
            D_00249914->flags &= ~8;
            D_00249920[2] = 0.0f;
            break;
        case 1:
            D_00249920[1] += -4.0f;
            obj = D_00249914;
            p = gLaneGameRunner->position;
            obj->x += D_00249920[0];
            obj->y += D_00249920[1];
            obj->z += D_00249920[2];
            dz = obj->z - p[4];
            dx = obj->x - p[2];
            dy = obj->y - p[3];
            if ((njSqrt((dx * dx) + (dz * dz)) < 20.0f) && (__builtin_fabsf(dy) < 40.0f)) {
            D_00249918 = 2;
            gLaneGameRunnerDelay = 150;
            do {
            }
            while (0);
            SndPlay(SndAlloc(0xDB7), 0xDB7);
        }
            if (D_00249914->y < (-100.0f)) {
            D_00249918 = 3;
        }
            break;
        case 2:
            if (gLaneGameRunnerDelay > 0) {
            gLaneGameRunnerDelay--;
            p = gLaneGameRunner->position;
            D_00249914->x = p[2];
            D_00249914->y = p[3];
            D_00249914->z = p[4];
            break;
        }
            D_00249920[0] = RandScaleMiniGameDraw(15.0f);
            D_00249920[1] = 0.0f;
            D_00249920[2] = RandSpreadMiniGameDraw(15.0f);
            D_00249918 = 3;
            break;
        case 3:
            D_00249920[1] += -4.0f;
            ;
            D_00249914->x += D_00249920[0];
            D_00249914->y += D_00249920[1];
            D_00249914->z += D_00249920[2];
            if (D_00249914->y < (-500.0f)) {
            D_00249914->flags |= 8;
            D_00249918 = 0;
            D_0024991A = D_0023B9A0[gLaneGameLevel] + RandScaleMiniGameDraw(30.0f);
        }
            break;
    }
}
