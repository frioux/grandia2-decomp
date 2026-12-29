#include "common.h"
#include "slots.h"

extern s32 btlActingUnit;
extern s32 D_00165C50;
extern void func_0011A2C8(void *, s32);
extern void func_0011E278(void *, s32, s32);
extern void func_0011E418(void *);
extern void func_00136A68(s32);

void func_00157678(void *arg0) {
    s32 temp_a0;
    s32 temp_v1;
    if ((*((s32 *) (((u8 *) arg0) + 0x50))) == 0) {
        temp_v1 = *((s32 *) (((u8 *) arg0) + 0x54));
        switch (temp_v1) {
            case 0:
                *((f32 *) (((u8 *) arg0) + 0x3C)) = 0.5f;
                if ((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 6) {
                if (btlActingUnit < 0xC) {
                    *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) | 8);
                }
                func_0011A2C8(arg0, 0x42);
                return;
            }
                *((s32 *) (((u8 *) arg0) + 0x54)) = 1;
                *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFF7);
            case 1:
                if ((*((f32 *) (((u8 *) arg0) + 0x38))) == (*((f32 *) (((u8 *) arg0) + 0x40)))) {
                temp_a0 = *((s32 *) (((*((s32 *) (((u8 *) arg0) + 0))) * 4) + ((u8 *) (&D_00165C50))));
                if (temp_a0 > 0) {
                    func_0011E278(arg0, (s32) (((((f32) (*((s32 (**)()) syRandSlot))()) * 0.000030517578f) * 5.0f) + 5.5f), 7);
                    func_00136A68(*((s32 *) (((u8 *) arg0) + 0)));
                    return;
                }
                func_0011E418(arg0);
            }
                break;
        }
    }
}
