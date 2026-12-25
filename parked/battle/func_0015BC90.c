#include "common.h"

typedef struct {
    u8 unk0[0x58];
    s32 target;
} Object;

extern s32 func_0015AB38(void *object);
extern s32 func_0015B658(void *object, s32 a);
extern void func_0011A2C8(void *object, s32 command);

s32 func_0015BC90(Object *object, s32 stronger) {
    s32 found = func_0015AB38(object);

    if (found == 0) {
        return 0;
    }
    if ((stronger != 0 && found >= 0x200 && func_0015B658(object, 1) != 0) || func_0015B658(object, 0) != 0) {
        object->target = found & 0xF;
        func_0011A2C8(object, 0xA0);
        return 1;
    }
    return 0;
}
