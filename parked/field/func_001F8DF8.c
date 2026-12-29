/* score 1124. The case dispatch and one saved address register differ. */
#include "common.h"
#include "slots.h"

typedef struct Screen {
    s32 mode;
    u8 pad4[0x28];
    f32 scale;
} Screen;

extern Screen D_00239E28;
extern s8 D_00239806;
extern s32 D_00239818;
extern s32 D_00239374;
extern s32 D_00239378;
extern s32 D_0023941C;
extern s32 D_00239418;
extern u8 *gFieldWorkBuffer;
extern u8 *D_0023AF68;
extern s32 gLibVersion;

void func_001F8B28(void);

/* Sets the screen up for the video mode in use. */
void func_001F8DF8(void) {
    s32 mode;
    f32 scale;

    switch ((*(s32 (**)(void))syCblCheckBroadcastSlot)()) {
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
    gLibVersion = (*(s32 (**)(void))func_0025DA60Slot)();
    D_00239E28.scale = scale;
    D_00239E28.mode = mode;
    D_00239806 = 1;
    (*(void (**)(s32))func_0025D260Slot)(0x120000);
    njChangeSystem(mode, D_00239818, D_00239806);
    (*(void (**)(s32, s32))func_002510C0_4Slot)(0xF, 6);
    njSetAspect(1.0f, scale);
    njInitVertexBuffer(0xFFFA0000, 0x10000, 0x2C000, 0x10000, 0x4000);
    func_0025F2C8(&D_00239374, &D_00239378);
    func_001F8B28();
    njInitMatrix(D_0023941C, 0x40, 1);
    D_00239418 = (s32)gFieldWorkBuffer;
    (*(void (**)(u8 *, s32))njInit3DSlot)(gFieldWorkBuffer, 0x800);
    D_0023AF68 = gFieldWorkBuffer + 0x21000;
    (*(void (**)(void))func_002595A0Slot)();
    (*(void (**)(s32))njPolygonCullingSlot)(1);
    njControl3D(0);
    CamFollowRequest(0xFF);
    njSetBorderColor(0);
    NO_TAIL_CALL();
}
