#include "common.h"
#include "field_draw.h"

extern void func_001BD460();
extern void func_001BD798();
extern s32 D_00237970;

void func_001BDD68(void) {
    func_001BD460();
    func_001BD798();
}

void func_001BDD88(void) {
    s32 temp_new;
    temp_new = D_00237970 & 0x1000;
    if ((!temp_new) && (D_00237970 & 4)) {
        func_001BD798();
    }
}

typedef struct {
    u8 unk0[0x14];
    f32 x0, y0;
    u8 unk1C[0x10];
    f32 x1, y1;
    f32 x2, y2;
    s32 unk3C;
    f32 x3, y3;
    u8 unk48[0x2C];
} QuadTextureEx;

void func_001BDDB8(QuadTextureEx *quad) {
    QuadTextureEx copy = *quad;
    f32 x = gScreenScale[gScreenScaleIndex].x;
    f32 y = gScreenScale[gScreenScaleIndex].y;

    copy.x1 *= x;
    copy.x2 *= x;
    copy.x0 *= x;
    copy.x3 *= x;
    copy.y1 *= y;
    copy.y2 *= y;
    copy.y0 *= y;
    copy.y3 *= y;
    (*(void (**)(QuadTextureEx *))0x100608)(&copy);
}

void func_001BDF38(QuadTextureEx *quad) {
    QuadTextureEx copy = *quad;
    f32 x = gScreenScale[gScreenScaleIndex].x;
    f32 y = gScreenScale[gScreenScaleIndex].spriteY;

    copy.x1 *= x;
    copy.x2 *= x;
    copy.x0 *= x;
    copy.x3 *= x;
    copy.y1 *= y;
    copy.y2 *= y;
    copy.y0 *= y;
    copy.y3 *= y;
    (*(void (**)(QuadTextureEx *))0x100608)(&copy);
}

void func_001BE0B8(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].y;

        p->x *= x;
        p->y *= y;
        p++;
    }
    (*(void (**)(NJS_POINT2COL *, s32, f32, u32))0x100648)(poly, n, pri, attr);
}

void func_001BE148(NJS_POINT2COL *poly, s32 n, f32 pri, u32 attr) {
    NJS_POINT2 *p = poly->p;
    u32 i;

    for (i = 0; i < poly->num; i++) {
        f32 x = gScreenScale[gScreenScaleIndex].x;
        f32 y = gScreenScale[gScreenScaleIndex].spriteY;

        p->x *= x;
        p->y *= y;
        p++;
    }
    (*(void (**)(NJS_POINT2COL *, s32, f32, u32))0x100648)(poly, n, pri, attr);
}
