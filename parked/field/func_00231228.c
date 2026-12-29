/* score 1985 - 5 instructions more than the disc, so the shape of the code differs */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    u8 pad0[8];
    Vec position;
} S231228Model;
typedef struct  {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 angle;
    S231228Model *model;
} S231228Actor;
typedef struct  {
    s32 unk0;
    u32 flags;
} S231228Effect;
typedef struct  {
    s32 unk0;
    f32 x;
    f32 y;
    s32 unkC;
    s16 unk10;
} S231228Slot;
extern s16 D_00249884;
extern s16 D_0024989A;
extern s16 D_00249898;
extern s16 D_0024989C;
extern Vec D_00249888;
extern s32 D_00249894;
extern s16 D_002498A0;
extern S231228Actor *D_002498A4;
extern s16 D_002498A8;
extern s16 D_002498AA;
extern s16 D_002498AC;
extern s16 D_002498AE;
extern s16 D_002498B0;
extern S231228Slot D_002498B8[3];
extern S231228Effect *D_002498F8[3];
extern S231228Effect *D_00249908[3];
extern S231228Effect *D_00249914;
extern s16 D_00249918;
extern s16 D_0024991A;
extern s16 D_0023B8DA;
extern s16 D_0023B9A0[];
extern S231228Actor *PartyGetMemberById();
extern void ChrObjSetMotionNumberMiniGameDraw(S231228Model *, s32);
extern void ChrObjSetMotionFrameMiniGameDraw(S231228Model *, f32);
extern S231228Effect *FldObjFindById(s32);
extern S231228Effect *ChrModelFindPart(S231228Effect *, s32);
extern void func_00230A30(void);
extern void func_00231540(f32);

void func_00231228(void) {
    S231228Actor *actor;
    S231228Model *model;
    S231228Effect *effect;
    s32 i;
    D_00249884 = -1;
    D_0024989A = 30;
    D_00249898 = 30;
    D_0024989C = 0;
    actor = PartyGetMemberById(1, i);
    model = actor->model;
    D_00249888.x = model->position.x;
    actor->flags |= 0x40;
    D_002498A4 = actor;
    D_00249888.y = model->position.y;
    D_00249888.z = model->position.z;
    D_00249894 = actor->angle;
    D_002498AA = 1;
    actor->angle = -0x4000;
    D_002498A8 = 1;
    model->position.x = 4200.0f;
    model->position.z = 650.0f;
    model->position.y = 0.0f;
    ChrObjSetMotionNumberMiniGameDraw(model, 1);
    ChrObjSetMotionFrameMiniGameDraw(D_002498A4->model, 0.0f);
    D_002498AC = 0;
    D_002498AE = 0;
    D_002498B0 = 0;
    D_002498A0 = 0;
    effect = FldObjFindById(1);
    D_002498F8[0] = ChrModelFindPart(effect, 1);
    D_002498F8[1] = ChrModelFindPart(effect, 2);
    D_002498F8[2] = ChrModelFindPart(effect, 3);
    D_00249908[0] = ChrModelFindPart(effect, 4);
    D_00249908[1] = ChrModelFindPart(effect, 5);
    D_00249908[2] = ChrModelFindPart(effect, 6);
    D_002498F8[0]->flags &= ~1;
    D_002498F8[1]->flags &= ~1;
    D_002498F8[2]->flags &= ~1;
    D_00249908[0]->flags &= ~8;
    D_00249908[1]->flags &= ~8;
    D_00249908[2]->flags &= ~8;
    for (i = 0; i < 3; i++) {
        D_002498B8[i].unk0 = 1;
        D_002498B8[i].y = -700.0f;
        D_002498B8[i].x = -700.0f;
        D_002498B8[i].unkC = 0;
        D_002498B8[i].unk10 = 0;
    }
    func_00230A30();
    effect = FldObjFindById(2);
    D_00249914 = effect;
    do {
    }
    while (0);
    D_00249918 = 0;
    effect->flags |= 8;
    func_00231540(60.0f);
    D_0024991A = D_0023B9A0[D_0023B8DA] + 60.0f;
}
