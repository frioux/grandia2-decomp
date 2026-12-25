#include "common.h"

typedef struct {
    s32 unk0[8];
} Block;

extern u8 D_00187C50[];
extern void func_00181A08(Block *, s32, f32, f32, f32, s32, f32, f32, s32, void *, s32);

void func_00182930(s32 arg0, f32 x, f32 y) {
    Block block;

    func_00181A08(&block, 0x22, -16.0f, x, y, 0, 1.0f, 1.0f, 0, D_00187C50, arg0);
}
