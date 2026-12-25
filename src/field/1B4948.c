#include "common.h"
#include "field_draw.h"

typedef struct {
    NJS_TEXANIM cell[2];
} MenuTitleAnim;
extern const MenuTitleAnim D_00240A70;
extern void func_001BBD20(s32 n, f32 x, f32 y);
extern void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);

void func_001B4948(void) {
    MenuTitleAnim anim = D_00240A70;

    func_001BBD20(6, 32.0f, 40.0f);
    func_001BBC70(anim.cell, 1, 70.0f, 44.0f);
}
