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
extern s32 func_0015BC90(void *object, s32 a, f32 b);
extern s32 func_0015C6A8(void *object);
extern void func_0015C630(void *object);

void func_0015C728(Object *object) {
    if (func_0015BC90(object, 0, 0.3f) == 0 && func_0015C6A8(object) == 0) {
        if ((*(s32 (**)(void))0x101970)() * (1.0f / 32768) < 0.2f) {
            func_0015C630(object);
        } else {
            object->target = func_00159610(object, 0, 4);
            func_0011A2C8(object, 0x85);
        }
    }
}
