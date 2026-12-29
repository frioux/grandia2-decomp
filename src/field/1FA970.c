#include "common.h"
#include "slots.h"

// score 20: one call through the table takes v0 where this takes v1

extern s32 D_0023947C;
extern s8 D_00239809;
extern s32 D_00239824;
extern u8 gParty[];
extern u8 camField[];
extern u8 D_0023A2C8[];
extern u8 D_0023A308[];
extern void DebugDrawMapWalls(void);
extern void MsgAutoCloseHold(void);
extern void PartyDrawPass(u8 *);
extern void ChrTenantDrawPass(void);
extern void EvtAreaDebugDrawList(s32);
extern void func_001F3C10(void);
extern s32 FieldErrorGet(void);
extern void FldObjDrawAll(void);
extern void func_00212E10(void);
extern void func_00213360(u8 *);
extern void func_002148C0(void);
extern void func_00218CE8(void);
extern void ShadowUpdateAngles(void);
extern void func_0021EA40(void);
extern void FldBgDraw(void);
extern void func_002230B0(void);
extern void func_00224FC0(void);
extern void func_00225E80(void);
extern void func_00229518(void);

/* draws the field's frame, when nothing else owns the screen */
void FieldDraw(void) {
    if (D_0023947C == 0 && FieldErrorGet() == 0) {
        MsgAutoCloseHold();
        func_00212E10();
        func_00213360(camField);
        njGetMatrix(D_0023A2C8);
        njSetMatrix(D_0023A308, D_0023A2C8);
        njInvertMatrix(D_0023A308);
        func_002148C0();
        func_0021EA40();
        func_00218CE8();
        ShadowUpdateAngles();
        njControl3D(0);
        ShadowUpdateAngles();
        PartyDrawPass(gParty);
        ChrTenantDrawPass();
        func_001F3C10();
        CamFollowRequest(D_00239824);
        njControl3D(0x2400);
        FldObjDrawAll();
        njControl3D(0);
        func_00225E80();
        FldBgDraw();
        func_00229518();
        func_002230B0();
        func_00224FC0();
        if (D_00239809 == 1) {
            EvtAreaDebugDrawList(1);
        }
        DebugDrawMapWalls();
    }
}
