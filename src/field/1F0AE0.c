#include "common.h"

extern void *FldBgFindById(s16);
extern void FldBgLoadTextures(s16);
extern s32 FldBgReleaseTextures(s16);

s32 OccBgForward(void *arg0) {
    void *temp_s1;
    void *temp_v0;
    temp_s1 = arg0 + 0x20;
    if ((*((s16 *) (((u8 *) temp_s1) + 2))) == 0) {
        FldBgLoadTextures(*((s16 *) (((u8 *) arg0) + 0x20)));
        temp_v0 = FldBgFindById(*((s16 *) (((u8 *) arg0) + 0x20)));
        if (temp_v0 != 0) {
            *((f32 *) (((u8 *) temp_v0) + 0x14)) = (f32) (*((s16 *) (((u8 *) temp_s1) + 4)));
            *((f32 *) (((u8 *) temp_v0) + 0x18)) = (f32) (*((s16 *) (((u8 *) temp_s1) + 6)));
            *((f32 *) (((u8 *) temp_v0) + 8)) = (f32) (*((f32 *) (((u8 *) temp_s1) + 0xC)));
            *((f32 *) (((u8 *) temp_v0) + 0xC)) = (f32) (*((f32 *) (((u8 *) temp_s1) + 8)));
            *((f32 *) (((u8 *) temp_v0) + 0x10)) = (f32) (*((f32 *) (((u8 *) temp_s1) + 0x10)));
        }
    } else {
        return FldBgReleaseTextures(*((s16 *) (((u8 *) arg0) + 0x20)));
    }
}
