#include "common.h"
#include "battle.h"

extern void func_0015F450(f32 *);
extern void FieldMatrixRotate(s32, s32, s32);

void FieldNodeRotate(s32 *args) {
    FieldMatrixRotate(args[0], args[1], args[2]);
}
