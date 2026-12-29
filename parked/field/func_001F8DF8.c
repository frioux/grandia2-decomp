#include "common.h"
#include "slots.h"

typedef struct Screen {
    s32 mode;
    u8 pad4[0x28];
    f32 scale;
} Screen;

extern Screen gFieldDisplay;
extern s8 gDebugDisplayFrameCount;
extern s32 D_00239818;
extern s32 gFieldHeapFreeAtStart;
extern s32 gFieldHeapBlockAtStart;
extern s32 gCamMatrixStack;
extern s32 D_00239418;
extern u8 *gFieldWorkBuffer;
extern u8 *gFieldNodeShapeBuffer;
extern s32 gLibVersion;

void FieldMemLayoutInit(void);

/* Sets the screen up for the video mode in use. */
void func_001F8DF8(void) {
    s32 mode;
    f32 scale;

    switch (syCblCheckBroadcast()) {
    case 1:
        scale = 1.0f;
        mode = 1;
        break;
    case 0:
        scale = 0.91f;
        mode = 0x38;
        break;
    case 2:
        scale = 1.09f;
        mode = 0x3A;
        break;
    }
    gLibVersion = (*(u32 (**)(void))njVersionSlot)();
    gFieldDisplay.mode = mode;
    gFieldDisplay.scale = scale;
    gDebugDisplayFrameCount = 1;
    (*(void (**)(s32))func_0025D260Slot)(0x120000);
    njChangeSystem(mode, D_00239818, gDebugDisplayFrameCount);
    (*(void (**)(s32, s32))func_002510C0_4Slot)(0xF, 6);
    njSetAspect(1.0f, scale);
    njInitVertexBuffer(0xFFFA0000, 0x10000, 0x2C000, 0x10000, 0x4000);
    syMallocStat(&gFieldHeapFreeAtStart, &gFieldHeapBlockAtStart);
    FieldMemLayoutInit();
    njInitMatrix(gCamMatrixStack, 0x40, 1);
    D_00239418 = (s32)gFieldWorkBuffer;
    (*(void (**)(u8 *, s32))njInit3DSlot)(gFieldWorkBuffer, 0x800);
    gFieldNodeShapeBuffer = gFieldWorkBuffer + 0x21000;
    (*(void (**)(u8 *))func_002595A0Slot)(gFieldNodeShapeBuffer);
    (*(void (**)(s32))njPolygonCullingSlot)(1);
    njControl3D(0);
    CamFollowRequest(0xFF);
    njSetBorderColor(0);
    NO_TAIL_CALL();
}
