#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 D_00108310[];
extern u8 btlActingUnitPtr[];
extern u8 btlRewardPtr[];
extern s32 func_019B1070(s32);
extern s32 func_019B10B8(s32);

void func_019B1108(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            if (M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x134) <= 0) {
                M(s32, a0, 0x50) = 2;
                return;
            }
            M(s32, a0, 0x118) = func_0010F410(4);
            v8 = M(s32, a0, 0x118);
            SePlay(21, (a0 + 128));
            func_0011A370(a0);
            CameraStart(2, 64, a0, 0);
            M(s32, a0, 0x54)++;
        case 1:
            func_019B1070(a0);
            if (!((M(s32, a0, 0x4c) < 33) || *(s32 *)v8)) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            func_00131F40(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)btlRewardPtr, 0x4) = ((M(s32, *(s32 *)btlRewardPtr, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)btlRewardPtr) = ((*(s32 *)(*(s32 *)btlRewardPtr)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)btlRewardPtr, 0x8) = ((M(s32, *(s32 *)btlRewardPtr, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)btlRewardPtr, 0xc) = ((M(s32, *(s32 *)btlRewardPtr, 0xc)) + (M(s32, v4, 0xb4)));
            func_0010D790(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 204);
            func_0010D790(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x20), 208);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) >= 33) {
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            } else if (M(s32, a0, 0x4c) == 32) {
                func_0011A400(*(s32 *)a0);
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 4) {
                if (!((*(s32 *)(*(s32 *)D_00108310) <= 0) || (*(s32 *)(*(s32 *)btlActingUnitPtr) != 12))) {
                    CameraStart(1, 128, 0, 0);
                }
                func_0011A2C8(a0, 1);
                func_019B10B8(a0);
                return;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 32) {
            func_00131F40(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)btlRewardPtr, 0x4) = ((M(s32, *(s32 *)btlRewardPtr, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)btlRewardPtr) = ((*(s32 *)(*(s32 *)btlRewardPtr)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)btlRewardPtr, 0x8) = ((M(s32, *(s32 *)btlRewardPtr, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)btlRewardPtr, 0xc) = ((M(s32, *(s32 *)btlRewardPtr, 0xc)) + (M(s32, v4, 0xb4)));
            func_0011A2C8(a0, 1);
        }
        break;
    }
}
