#include "common.h"
#include "slots.h"

extern void MenuFreeTextures(s32);
extern void MenuSetupStatusLabels();
extern void FieldRunProgram(s32);

void func_001FBB58(s32 arg0) {
    MenuFreeTextures(0x10);
    FieldRunProgram(arg0);
    MenuSetupStatusLabels();
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    u8 pad0[0x10];
    Vec position;
    u8 pad1C[0x20];
    f32 zoom;
} Camera;
extern void OccRotToVecStub(Vec *, Vec *);
extern void OccVecToRotStub(Vec *, Vec *);
extern void FldMoveCmdGlobalAdd11(s32, s32);
extern void FldMoveCmdGlobalAdd12(s32, f32);
extern void FieldDraw(void);
extern s32 CamScrExec(s32, u8 *, s32);
extern Camera *func_0021A4C0(s32);
extern void func_00222500(u32, f32);
extern s32 D_00239458;
extern s32 D_0023947C;
extern s32 D_00239480;
extern s32 D_00239484;
extern s32 D_00239488;
extern u8 camField[];
extern f32 D_00247200[2];
extern f32 D_00247208;
extern f32 D_0024720C;

/* the effect between the field and a battle, one of five chosen by
   D_00239458; 1 when it has finished */
s32 FieldBattleTransitionTick(void) {
    Vec offset;
    Vec angle;
    Camera *camera;

    if (D_00239458 < 4) {
        FieldDraw();
        switch (D_00239458) {
        case 0:
            D_00239484 = CamScrExec(D_00239484, camField, 0);
            if (D_00239480 == 15) {
                func_00222500(0, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            D_00239480++;
            if (D_00239484 == 0) {
                D_00239480 = 0;
                D_00239484 = 0x10;
                return 1;
            }
            break;
        case 1:
            D_00239488 = CamScrExec(D_00239488, camField, 0);
            if (D_00239480 == 15) {
                func_00222500(0, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            D_00239480++;
            if (D_00239488 == 0) {
                D_00239480 = 0;
                D_00239488 = 0x11;
                return 1;
            }
            break;
        case 2:
            camera = func_0021A4C0(2);
            offset.x = -camera->position.x;
            offset.y = -camera->position.y;
            offset.z = -camera->position.z;
            OccRotToVecStub(&offset, &angle);
            if (D_00239480 == 0) {
                D_00247200[0] = angle.x;
                D_00247200[1] = angle.y;
                D_00247208 = camera->zoom;
            }
            camera->zoom += 0.07f;
            angle.y += D_00239480 * 3;
            OccVecToRotStub(&angle, &offset);
            camera->position.x = offset.x;
            camera->position.y = offset.y;
            camera->position.z = offset.z;
            if (D_00239480 == 15) {
                func_00222500(0xFFFFFF, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            if (D_00239480 == 45) {
                FldMoveCmdGlobalAdd11(0, 15);
            }
            D_00239480++;
            if (D_00239480 > 60) {
                OccVecToRotStub((Vec *) D_00247200, &offset);
                camera->position.x = offset.x;
                D_00239480 = 0;
                camera->position.y = offset.y;
                camera->position.z = offset.z;
                camera->zoom = D_00247208;
                return 1;
            }
            break;
        case 3:
            camera = func_0021A4C0(1);
            if (D_00239480 == 0) {
                D_0024720C = camera->zoom;
            }
            camera->zoom += 0.08f;
            if (D_00239480 == 15) {
                func_00222500(0xFFFFFF, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            if (D_00239480 == 45) {
                FldMoveCmdGlobalAdd11(0, 15);
            }
            D_00239480++;
            if (D_00239480 > 60) {
                D_00239480 = 0;
                camera->zoom = D_0024720C;
                return 1;
            }
            break;
        }
    } else {
        if (D_00239480 == 0) {
            func_0025FB98();
            D_0023947C = 1;
            D_00239480++;
            return 0;
        }
        D_00239480++;
        if (D_00239480 != 15) {
            if (D_00239480 > 30) {
                D_00239480 = 0;
                D_0023947C = 0;
                return 1;
            }
        } else {
            func_00222500(0, 0.0f);
            FldMoveCmdGlobalAdd12(15, 1.0f);
        }
    }
    return 0;
}
