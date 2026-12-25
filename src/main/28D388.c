#include "common.h"

extern s32 D_003F8D38;
extern s32 D_003F8D3C;
extern s32 D_003F8DF8;
extern s32 D_003F94F0;
extern s32 D_003F94F4;
extern s32 D_003F94F8;
extern s32 D_003F952C;
extern s32 D_003F9530;

void func_0028D388(void) {
    if ((D_003F8D3C != 3) && (D_003F8D38 != D_003F9530)) {
        if (D_003F952C != 0) {
            D_003F952C = 0;
            D_003F94F0 += 0x400;
        }
        if (D_003F8D38 < D_003F9530) {
            if (D_003F94F8 == 0) {
                D_003F952C = 1;
            }
        }
        D_003F94F8 = 0;
        D_003F9530 = D_003F8D38;
    }
    D_003F8DF8 = D_003F94F0 + D_003F8D38;
    if ((D_003F952C != 0) && (D_003F9530 >= D_003F8D38)) {
        D_003F8DF8 = (D_003F94F0 + D_003F8D38) + 0x400;
    }
    D_003F94F4 = (D_003F94F4 < D_003F8DF8) ? (D_003F8DF8) : (D_003F94F4);
}
