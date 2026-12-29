#include "common.h"

extern u16 gFldLensFlareMask;
extern u16 gFldLensFlareOn;
extern f32 gFldLensFlareScale;
extern f32 gFldLensFlareDefaultDistance;
extern f32 gFldLensFlareDistance;
extern f32 gFldLensFlareAngle;
extern s32 gFldLensFlareOffset;

typedef struct {
    f32 unk0;
    f32 unk4;
} S224B10_arg3;

void FldLensFlareGet(u16 *arg0, u16 *arg1, void *arg2, S224B10_arg3 *arg3) {
    f32 temp_f_0;
    f32 temp_f_2;
    *arg0 = gFldLensFlareMask;
    *arg1 = gFldLensFlareOn;
    *((f32 *) (((u8 *) arg2) + 0)) = (f32) gFldLensFlareScale;
    temp_f_0 = gFldLensFlareDefaultDistance;
    temp_f_2 = gFldLensFlareDistance;
    *((f32 *) (((u8 *) arg2) + 0xC)) = (f32) gFldLensFlareAngle;
    *((f32 *) (((u8 *) arg2) + 8)) = (f32) temp_f_2;
    *((f32 *) (((u8 *) arg2) + 4)) = (f32) temp_f_0;
    arg3->unk0 = (f32) (*((f32 *) (((u8 *) (&gFldLensFlareOffset)) + 0)));
    arg3->unk4 = (f32) (-(*((f32 *) (((u8 *) (&gFldLensFlareOffset)) + 4))));
}
