#include "common.h"
#include "field_draw.h"
#include "slots.h"

extern u16 gLogoNumber;
extern void *gLogoTexBuffer;
extern u8 gLogoTexMemList[];
extern u8 gLogoTexName[];
extern u8 gLogoTexList[];
extern void FadeStart(s8 state, f32 step);

void LogoLoad(void) {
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
    (*(void (**)(void *, s32))njInitTextureSlot)(gLogoTexMemList, 0x80);
    gLogoTexBuffer = (*(void *(**)(s32))memAllocSlot)(0x100020);
    njInitTextureBuffer(gLogoTexBuffer, 0x100020);
    switch (gLogoNumber) {
    case 0:
        (*(void (**)(void *, char *, s32, s32))njSetTextureNameSlot)(gLogoTexName, STR_0010AD10, 0, 0x800000);
        break;
    case 1:
        (*(void (**)(void *, char *, s32, s32))njSetTextureNameSlot)(gLogoTexName, STR_0010AD20, 0, 0x800000);
        break;
    case 2:
        (*(void (**)(void *, char *, s32, s32))njSetTextureNameSlot)(gLogoTexName, STR_0010AD30, 0, 0x800000);
        break;
    }
    if ((*(s32 (**)(void *))njLoadTextureSlot)(gLogoTexList) == -1) {
        memFree(gLogoTexBuffer);
        IpPanelUpdate();
        syBtExit();
    }
    memFree(gLogoTexBuffer);
    njSetTexture(gLogoTexList);
    njFogDisable();
    FadeStart(-1, 0.0f);
}
