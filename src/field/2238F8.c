#include "common.h"

extern s32 D_0023B184;
extern s32 D_0023B188;

void func_002238F8(s32 arg0) {
    void *temp_v0;
    void *temp_v1;
    *((u8 *) ((arg0 * 8) + D_0023B188)) = 0;
    temp_v0 = D_0023B184 + (arg0 * 0x18);
    *((f32 *) (((u8 *) temp_v0) + 0xC)) = -8000.0f;
    temp_v1 = temp_v0 + 0xC;
    *((f32 *) (((u8 *) temp_v1) + 8)) = -8000.0f;
    *((f32 *) (((u8 *) temp_v1) + 4)) = -8000.0f;
    *((f32 *) (((u8 *) temp_v0) + 0)) = (f32) (*((f32 *) (((u8 *) temp_v0) + 0xC)));
    *((f32 *) (((u8 *) temp_v0) + 4)) = (f32) (*((f32 *) (((u8 *) temp_v1) + 4)));
    *((f32 *) (((u8 *) temp_v0) + 8)) = (f32) (*((f32 *) (((u8 *) temp_v1) + 8)));
}
