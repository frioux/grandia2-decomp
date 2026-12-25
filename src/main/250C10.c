#include "common.h"

extern void func_00258FD0(void);

void func_00250C10(void) {
    func_00258FD0();
}

void func_00250C18(void) {
}

typedef struct {
    u8 b[0x14];
} Tex;
typedef struct {
    f32 x;
    f32 y;
    s32 unk8;
    f32 sx;
    f32 sy;
    s32 flags;
    void *list;
    Tex *tex;
} Sprite;
extern Tex D_002AF468[];
extern u8 D_002AF460[];
extern Sprite D_002B3608;
extern void njDrawSprite2D(Sprite *, s32, s32, f32);

void func_00250C20(s32 index) {
    D_002B3608.x = 64.0f;
    D_002B3608.y = 24.0f;
    D_002B3608.sx = 1.0f;
    D_002B3608.sy = 1.0f;
    D_002B3608.list = D_002AF460;
    D_002B3608.tex = &D_002AF468[index];
    D_002B3608.flags = 0;
    njDrawSprite2D(&D_002B3608, 0, 1, -1500.0f);
}
