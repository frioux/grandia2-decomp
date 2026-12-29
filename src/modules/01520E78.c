#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlMoviePlayerPtr[];
extern u8 D_01521170[];

void func_01520E78(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = *(s32 *)D_01521170;
    v14 = M(s32, v10, 0x14);
    if (a1 == 30) {
        M(s32, v14, 0x18)++;
    } else if (a1 == 120) {
        if (((M(s32, (((M(s32, M(s32, v10, 0x18), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x1c0)) & 128)) {
            M(s32, v14, 0x14) = 1;
        } else {
            M(s32, v14, 0x14) = 0;
        }
        func_0011DEB0(M(s32, v10, 0x18), 0);
    } else if (a1 == 138) {
        movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
        ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
        func_0012BD10(1.0f, 1.0f, 1.0f);
        func_0012B4D0(1);
        M(s32, v10, 0x8)++;
    }
    switch (a1) {
    case 30:
        SePlayHeld(0x5cf, 0);
        break;
    case 53:
        SePlayHeld(0x5d0, 0);
        break;
    case 80:
        SePlayEx(0x5d1, 8, 32, 0);
        SePlayEx(0x5d2, 8, 224, 0);
        break;
    case 117:
        SePlayHeld(0x5d3, 0);
        break;
    }
}
