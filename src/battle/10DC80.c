#include "common.h"
#include "slots.h"

extern s32 D_00161AB0;

void func_0010DC80(void) {
    njReleaseTextureAll();
    func_00257068(0x38, 0, 1);
    njSetAspect(1.0f, 0.91f);
    njInitVertexBuffer(0xFFFA0000, 0x8000, 0x40000, 0x8000, 0);
    njInitTexture(D_00161AB0, 0x100);
    func_0025E270();
    func_0025E2A0(3);
    func_00259598(0, 0, 0);
    (*((void (**)(s32)) njPrintSizeSlot))(0xE);
}
