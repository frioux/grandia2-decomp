#include "common.h"

extern s32 MapWallListGetCount();
extern s32 *MapWallGet(s32);
extern void func_001DCA38(void *, s32, f32);
extern void func_001DCCB8(s32 *, s32, f32);

void func_001DCD40(s32 arg0, f32 fparg0) {
    s32 *temp_v0_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s0;
    var_s0 = 0;
    temp_v0 = MapWallListGetCount();
    if (temp_v0 > 0) {
        do {
            temp_v0_2 = MapWallGet(var_s0);
            temp_v1 = *temp_v0_2;
            if (temp_v1 == 1) {
                func_001DCA38((s32 *) (((u8 *) temp_v0_2) + 4), arg0, fparg0);
            } else
                if (temp_v1 == 2) {
                func_001DCCB8((s32 *) (((u8 *) temp_v0_2) + 4), arg0, fparg0);
            }
            var_s0 += 1;
        }
        while (var_s0 < temp_v0);
    }
}
