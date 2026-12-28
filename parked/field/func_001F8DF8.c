/* score 1124. The case dispatch and one saved address register differ. */
#include "common.h"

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
extern u8 *D_0023A3D4;
extern u8 *D_0023AF68;
extern s32 gLibVersion;

void func_001F8B28(void);

/* Sets the screen up for the video mode in use. */
void func_001F8DF8(void) {
    s32 mode;
    f32 scale;

    switch ((*(s32 (**)(void))0x10175C)()) {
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
    gLibVersion = (*(s32 (**)(void))0x100AAC)();
    D_00239E28.scale = scale;
    D_00239E28.mode = mode;
    D_00239806 = 1;
    (*(void (**)(s32))0x100A1C)(0x120000);
    (*(void (**)(s32, s32, s32))0x10043C)(mode, D_00239818, D_00239806);
    (*(void (**)(s32, s32))0x103E20)(0xF, 6);
    (*(void (**)(f32, f32))0x100950)(1.0f, scale);
    (*(void (**)(s32, s32, s32, s32, s32))0x10072C)(0xFFFA0000, 0x10000, 0x2C000, 0x10000, 0x4000);
    (*(void (**)(s32 *, s32 *))0x1017B8)(&D_00239374, &D_00239378);
    func_001F8B28();
    (*(void (**)(s32, s32, s32))0x100710)(D_0023941C, 0x40, 1);
    D_00239418 = (s32)D_0023A3D4;
    (*(void (**)(u8 *, s32))0x100704)(D_0023A3D4, 0x800);
    D_0023AF68 = D_0023A3D4 + 0x21000;
    (*(void (**)(void))0x100718)();
    (*(void (**)(s32))0x100800)(1);
    (*(void (**)(s32))0x100594)(0);
    (*(void (**)(s32))0x100968)(0xFF);
    (*(void (**)(s32))0x100958)(0);
    NO_TAIL_CALL();
}
