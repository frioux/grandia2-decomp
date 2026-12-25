#include "common.h"

typedef struct {
    u8 unk0[0x58];
    s32 target;
    u8 unk5C[0xD4];
    s32 unk130;
    s32 unk134;
} Object;

extern s32 func_00159610(void *object, s32 a, s32 b);
extern void func_0011A2C8(void *object, s32 command);

s32 func_0015C6A8(Object *object) {
    if ((f32)object->unk134 / (f32)object->unk130 <= 0.1f) {
        object->target = func_00159610(object, 0, 4);
        func_0011A2C8(object, 0x84);
        return 1;
    }
    return 0;
}
