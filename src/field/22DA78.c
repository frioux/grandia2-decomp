#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 pos[3];
} S22DA78Model;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
    S22DA78Model *model;
} S22DA78Actor;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    S22DA78Model *model;
    u8 pad10[0x14];
    s32 angle;
} S22DA78Object;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    s32 unk10;
    f32 unk14;
} S249860;

extern s16 D_002497E0;
extern f32 D_002497E8[2][3];
extern s32 D_00249800[2];
extern s16 D_00249808;
extern s16 D_00249810[2];
extern S249860 D_00249830[2];
extern S249860 *D_00249860;
extern S249860 *D_00249864;
extern S22DA78Actor *D_00249868;
extern S22DA78Object *D_0024986C;
extern S22DA78Actor *D_00249870;
extern s16 D_00249874;
extern s16 D_00249876;
extern s16 D_0023B382;
extern f32 D_0023B7D8[];
extern f32 D_0023B818[];
extern void func_002002A0(s32);
extern S22DA78Actor *PartyGetMemberById(s32);
extern S22DA78Object *ChrTenantFindById(s32);
extern S22DA78Actor *PartyMemberGet(s32);
extern void ChrObjSetMotionNumberMiniGame(S22DA78Model *, s32);
extern void func_0022C058(S22DA78Model *, s32, s32);
extern void ChrObjSetMotionFrameMiniGame(S22DA78Model *, f32);

void func_0022DA78(void) {
    S22DA78Actor *actor;
    s32 i;

    D_00249860 = &D_00249830[0];
    D_00249864 = &D_00249830[1];
    D_002497E0 = -1;
    D_00249808 = 0;
    D_00249810[1] = D_00249810[0] = 0;
    D_00249860->z = D_0023B7D8[D_0023B382];
    D_00249864->z = D_0023B818[D_0023B382];
    D_00249874 = 2;
    D_00249876 = 30;
    func_002002A0(1);

    D_00249868 = PartyGetMemberById(1);
    D_00249868->flags |= 0x40;
    ChrObjSetMotionNumberMiniGame(D_00249868->model, 0x81);
    func_0022C058(D_00249868->model, 0x400, 1);
    func_0022C058(D_00249868->model, 0x1000, 0);
    ChrObjSetMotionFrameMiniGame(D_00249868->model, 0.0f);
    D_00249870 = PartyGetMemberById(2);
    D_0024986C = ChrTenantFindById(0x65);
    D_0024986C->flags |= 0x40;
    ChrObjSetMotionNumberMiniGame(D_0024986C->model, 0x81);
    func_0022C058(D_0024986C->model, 0x400, 1);
    func_0022C058(D_0024986C->model, 0x1000, 0);
    ChrObjSetMotionFrameMiniGame(D_0024986C->model, 0.0f);
    for (i = 0; i < 3; i++) {
        D_002497E8[0][i] = D_00249868->model->pos[i];
        D_002497E8[1][i] = D_0024986C->model->pos[i];
    }
    D_00249800[0] = D_00249868->angle;
    D_00249800[1] = D_0024986C->angle;
    if (D_0023B382 != 0) {
        for (i = 1; i < 4; i++) {
            actor = PartyMemberGet(i);
            if (actor != NULL) {
                actor->flags ^= 1;
            }
        }
    }
    D_00249868->model->pos[0] = 0.0f;
    D_00249868->model->pos[1] = 0.0f;
    D_00249868->model->pos[2] = 60.0f;
    D_00249868->angle = 0;
    D_0024986C->model->pos[0] = 0.0f;
    D_0024986C->model->pos[1] = 0.0f;
    D_0024986C->model->pos[2] = -60.0f;
    D_0024986C->angle = 0x8000;
    if (D_0023B382 == 0) {
        D_00249870->model->pos[0] = -190.0f;
        D_00249870->model->pos[1] = 0.0f;
        D_00249870->model->pos[2] = 130.0f;
        D_00249870->angle = -0x2AAA;
    }
    actor = PartyGetMemberById(9);
    if (actor != NULL) {
        actor->flags &= ~1;
    }
}
