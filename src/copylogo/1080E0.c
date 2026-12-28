#include "common.h"
#include "field_draw.h"

extern u16 gLogoNumber;
extern void *gLogoTexBuffer;
extern u8 gLogoTexMemList[];
extern u8 gLogoTexName[];
extern u8 gLogoTexList[];
extern void FadeStart(s8 state, f32 step);

void LogoLoad(void) {
    s32 height = 0x38;
    f32 scale;

    (*(void (**)(s32))0x100958)(0xFF000000);
    (*(void (**)(s32, s32, s32))0x100954)(0, 0, 0);
    switch ((*(u32 (**)(void))0x10175C)()) {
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
    (*(void (**)(f32, f32))0x100950)(1.0f, scale);
    (*(void (**)(s32, s32, s32))0x10043C)(height, 0, 1);
    (*(void (**)(s32, s32, s32, s32, s32))0x10072C)(0x27100, 0, 0x27100, 0, 0);
    (*(void (**)(char *))0x100300)(STR_0010AD00);
    (*(s32 (**)(char *))0x100300)(STR_0010AD08);
    (*(void (**)(void *, s32))0x100720)(gLogoTexMemList, 0x80);
    gLogoTexBuffer = (*(void *(**)(s32))0x1017A8)(0x100020);
    (*(void (**)(void *, s32))0x100724)(gLogoTexBuffer, 0x100020);
    switch (gLogoNumber) {
    case 0:
        (*(void (**)(void *, char *, s32, s32))0x100A20)(gLogoTexName, STR_0010AD10, 0, 0x800000);
        break;
    case 1:
        (*(void (**)(void *, char *, s32, s32))0x100A20)(gLogoTexName, STR_0010AD20, 0, 0x800000);
        break;
    case 2:
        (*(void (**)(void *, char *, s32, s32))0x100A20)(gLogoTexName, STR_0010AD30, 0, 0x800000);
        break;
    }
    if ((*(s32 (**)(void *))0x10077C)(gLogoTexList) == -1) {
        (*(void (**)(void *))0x101798)(gLogoTexBuffer);
        (*(void (**)(void))0x10065C)();
        (*(void (**)(void))0x101708)();
    }
    (*(void (**)(void *))0x101798)(gLogoTexBuffer);
    (*(s32 (**)(void *))0x100A14)(gLogoTexList);
    (*(void (**)(void))0x10066C)();
    FadeStart(-1, 0.0f);
}
