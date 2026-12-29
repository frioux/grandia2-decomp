#include "common.h"
#include "slots.h"

extern u16 D_0010AC9C;
extern void *D_00108970;
extern u8 D_00108978[];
extern u8 D_00108940[];
extern u8 D_00108900[];
extern void func_001085E8(s8 state, f32 step);

void func_001080E0(void) {
    s32 height = 0x38;
    f32 scale;

    njSetBorderColor(0xFF000000);
    njSetBackColor(0, 0, 0);
    switch (syCblCheckBroadcast()) {
    case 1:
        scale = 1.0f;
        height = 1;
        break;
    case 0:
        scale = 0.91f;
        break;
    case 2:
        scale = 1.09f;
        height = 0x3A;
        break;
    }
    njSetAspect(1.0f, scale);
    njChangeSystem(height, 0, 1);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    (*(void (**)(char *))gdFsChangeDirSlot)(STR_0010AD00);
    gdFsChangeDir(STR_0010AD08);
    (*(void (**)(void *, s32))njInitTextureSlot)(D_00108978, 0x80);
    D_00108970 = (*(void *(**)(s32))memAllocSlot)(0x100020);
    njInitTextureBuffer(D_00108970, 0x100020);
    switch (D_0010AC9C) {
    case 0:
        (*(void (**)(void *, char *, s32, s32))njSetTextureNameSlot)(D_00108940, STR_0010AD10, 0, 0x800000);
        break;
    case 1:
        (*(void (**)(void *, char *, s32, s32))njSetTextureNameSlot)(D_00108940, STR_0010AD20, 0, 0x800000);
        break;
    case 2:
        (*(void (**)(void *, char *, s32, s32))njSetTextureNameSlot)(D_00108940, STR_0010AD30, 0, 0x800000);
        break;
    }
    if ((*(s32 (**)(void *))njLoadTextureSlot)(D_00108900) == -1) {
        memFree(D_00108970);
        IpPanelUpdate();
        syBtExit();
    }
    memFree(D_00108970);
    njSetTexture(D_00108900);
    njFogDisable();
    func_001085E8(-1, 0.0f);
}
