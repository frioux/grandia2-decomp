#include "common.h"

extern s32 func_001E1B18(s32);
extern void func_001E3970(s32);

void func_001E4440(void *arg0) {
    s32 temp_v0;
    s32 var_s0;
    void *temp_s1;

    temp_s1 = arg0 + 0x20;
    if (*(s16 *)((u8 *)(arg0) + 0x20) == 1) {
        var_s0 = 0;
        if (*(s16 *)((u8 *)(temp_s1) + 8) >= 0) {
            do {
                temp_v0 = func_001E1B18(*(s16 *)((u8 *)(temp_s1) + 4) + var_s0);
                if (temp_v0 != 0) {
                    func_001E3970(temp_v0);
                }
                var_s0 += 1;
            } while (*(s16 *)((u8 *)(temp_s1) + 8) >= var_s0);
        }
    }
}
