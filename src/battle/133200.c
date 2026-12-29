#include "common.h"

typedef struct {
    f32 x, y;
} Vec2;

typedef struct {
    f32 x, y;
} Vec2f;

typedef struct {
    s32 pos;
    s32 color;
    s32 uv;
} Quad;

extern void func_0010AF20(Quad *, s32);
extern void func_0010AF88(Quad *);
extern void func_0010DEB8(Quad *, s32, s32, f32);
extern void func_0012A790(f32, f32, f32);

void IpPanelDraw(void) {
    Quad quad;
    s32 i;

    func_0010AF20(&quad, 4);
    for (i = 0; i < 4; i++) {
        ((s32 *)quad.color)[i] = 0x40C0C0C0;
    }
    ((Vec2f *)quad.pos)[0].x = 449.5f;
    ((Vec2f *)quad.pos)[0].y = 65.5f;
    ((Vec2f *)quad.pos)[1].x = 449.5f;
    ((Vec2f *)quad.pos)[1].y = 190.5f;
    ((Vec2f *)quad.pos)[2].x = 574.5f;
    ((Vec2f *)quad.pos)[2].y = 65.5f;
    ((Vec2f *)quad.pos)[3].x = 574.5f;
    ((Vec2f *)quad.pos)[3].y = 190.5f;
    func_0010DEB8(&quad, 2, 0x62, -2.8f);
    func_0010AF88(&quad);
    func_0012A790(512.0f, 128.0f, 0.0625f);
}
