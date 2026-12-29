/* score 2825 - store order and address reuse in the opening block */
#include "common.h"

typedef struct {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
} S22DA78Model;

typedef struct {
    u8 pad0[0x10];
    f32 z;
} S22DA78Model10;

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
    u8 pad0[8];
    f32 value;
    u8 padC[0xC];
} S22DA78Entry;

extern s16 D_002497E0;
extern f32 D_002497E8[6];
extern s32 D_00249800;
extern s32 D_00249804;
extern s16 D_00249808;
extern s16 gMiniGameWins[2];
extern S22DA78Entry D_00249830[2];
extern S22DA78Entry *gMiniGamePlayer;
extern S22DA78Entry *gMiniGameRival;
extern S22DA78Actor *D_00249868;
extern S22DA78Object *D_0024986C;
extern S22DA78Actor *D_00249870;
extern s16 gMiniGameRivalPhase;
extern s16 gMiniGameRivalPhaseTimer;
extern s16 gMiniGameLevel;
extern f32 D_0023B7D8[];
extern f32 D_0023B818[];
extern void func_002002A0(s32);
extern S22DA78Actor *PartyGetMemberById(s32);
extern S22DA78Object *ChrTenantFindById(s32);
extern S22DA78Actor *PartyMemberGet(s32);
extern void ChrObjSetMotionNumberMiniGame(S22DA78Model *, s32);
extern void ChrObjSetFlagsMiniGame(S22DA78Model *, s32, s32);
extern void ChrObjSetMotionFrameMiniGame(S22DA78Model *, f32);

void func_0022DA78(void) {
    f32 *from;
    f32 *to;
    S22DA78Actor *actor;
    S22DA78Object *object;
    S22DA78Model *model;
    f32 zero;
    S22DA78Entry *first;
    S22DA78Entry *second;
    s32 i;

    first = &D_00249830[0];
    second = &D_00249830[1];
    first->value = D_0023B7D8[gMiniGameLevel];
    gMiniGameWins[0] = 0;
    D_002497E0 = -1;
    second->value = D_0023B818[gMiniGameLevel];
    gMiniGameRivalPhase = 2;
    gMiniGameRivalPhaseTimer = 30;
    gMiniGamePlayer = first;
    gMiniGameRival = second;
    D_00249808 = 0;
    ((s16 *)&gMiniGameWins)[1] = 0;
    func_002002A0(1);
    zero = 0.0f;
    actor = PartyGetMemberById(1);
    D_00249868 = actor;
    actor->flags |= 0x40;
    ChrObjSetMotionNumberMiniGame(actor->model, 0x81);
    ChrObjSetFlagsMiniGame(D_00249868->model, 0x400, 1);
    ChrObjSetFlagsMiniGame(D_00249868->model, 0x1000, 0);
    ChrObjSetMotionFrameMiniGame(D_00249868->model, zero);
    D_00249870 = PartyGetMemberById(2);
    object = ChrTenantFindById(0x65);
    D_0024986C = object;
    object->flags |= 0x40;
    ChrObjSetMotionNumberMiniGame(object->model, 0x81);
    ChrObjSetFlagsMiniGame(D_0024986C->model, 0x400, 1);
    ChrObjSetFlagsMiniGame(D_0024986C->model, 0x1000, 0);
    ChrObjSetMotionFrameMiniGame(D_0024986C->model, zero);
    from = &D_00249868->model->x;
    to = &D_0024986C->model->x;
    for (i = 0; i < 3; i++) {
        D_002497E8[i] = from[i];
        D_002497E8[i + 3] = to[i];
    }
    D_00249800 = D_00249868->angle;
    D_00249804 = D_0024986C->angle;
    if (gMiniGameLevel != 0) {
        for (i = 1; i < 4; i++) {
            actor = PartyMemberGet(i);
            if (actor != 0) {
                actor->flags ^= 1;
            }
        }
    }
    model = D_00249868->model;
    ((S22DA78Model10 *)model)->z = 60.0f;
    model->x = 0.0f;
    model->y = 0.0f;
    D_00249868->angle = 0;
    model = D_0024986C->model;
    ((S22DA78Model10 *)model)->z = -60.0f;
    D_0024986C->angle = 0x8000;
    model->x = 0.0f;
    model->y = 0.0f;
    if (gMiniGameLevel == 0) {
        D_00249870->angle = -0x2AAA;
        model = D_00249870->model;
        ((S22DA78Model10 *)model)->z = 130.0f;
        model->x = -190.0f;
        model->y = 0.0f;
    }
    actor = PartyGetMemberById(9);
    if (actor != 0) {
        actor->flags &= 0xFFFE;
    }
}
