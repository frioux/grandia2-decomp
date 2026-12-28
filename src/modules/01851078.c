#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void func_01851078(s32 a0) {
    s32 v4;
    f32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    v4 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            *(Block12 *)(a0 + 0x108) = M(Block12, a0, 128);
            func_00138B18(a0);
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x28) = M(s32, v4, 0x30);
            M(s32, a0, 0x2c) = M(s32, v4, 0x44);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x58);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            func_001206A8(a0, 0, 1.0f, 1.0f, 1.0f);
            SePlay(27, (a0 + 128));
            M(s32, a0, 0xc) = 0;
            M(s32, a0, 0x50)++;
            M(s32, a0, 0x54) = 0;
            return;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            if (M(s32, a0, 0x4c) >= 15) {
                M(s32, a0, 0x54)++;
            }
            break;
        case 1:
            M(s32, a0, 0x28) = M(s32, v4, 0x34);
            M(s32, a0, 0x2c) = M(s32, v4, 0x48);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x5c);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            func_0010C908(a0, func_0010C130(a0, 4, 0));
            func_0010C908(a0, func_0010C130(a0, 4, 0));
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            v8 = njSqrt((((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80))) + ((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)) * (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))));
            v8 = (v8 + ((((f32)(M(s16, v4, 0xfc))) + M(f32, a0, 0x70)) + M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x70)));
            njPushMatrixEx();
            v8 = (v8 * 0.05f);
            vC = 0;
            while (vC < 20) {
                BtlUnitMoveClamped(a0, (njSin(M(s32, a0, 0xa8)) * v8), (njCos(M(s32, a0, 0xa8)) * v8));
                vC = (vC + 1);
            }
            njPopMatrixEx();
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 2:
            if (M(s32, a0, 0x4c) >= 2) {
                func_0010C908(a0, (M(f32, a0, 0x38) + 8.0f));
                func_001206A8(a0, 0, 1.0f, 1.0f, 1.0f);
                M(s32, a0, 0x4c) = 0;
                M(s32, a0, 0x54)++;
            }
            break;
        case 3:
            func_0012A5B0(a0, 0, 0.0f, 3);
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            M(f32, a0, 0xc) = (M(f32, a0, 0xc) + 0.0625f);
            if (1.0f < M(f32, a0, 0xc)) {
                M(f32, a0, 0xc) = 1.0f;
                M(s32, a0, 0x60) = ((M(s32, a0, 0x60)) & 0xfffffff7);
                M(s32, a0, 0x54)++;
            }
            break;
        case 4:
            M(s32, a0, 0xa8) = ((s32)((((double)atan2f((M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x80) - M(f32, a0, 0x80)), (M(f32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x5c)]), 0x88) - M(f32, a0, 0x88)))) * 65536.0) / 6.283184));
            if (!KeyListFind(a0, 1, 0)) {
                if (!KeyListFind(a0, 3, 0)) goto L734;
            }
            vC = M(s32, a0, 0x48);
            v10 = M(s32, a0, 0x74);
            M(s32, a0, 0x48) = 165;
            M(s32, a0, 0x74) = 0;
            M(s32, a0, 0x58) = M(s32, a0, 0x5c);
            if (func_0010C748(a0)) {
                v14 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
                M(s32, v14, 0x60) = ((M(s32, v14, 0x60)) | 1);
                func_0011CE28(a0, v14, (((M(s32, a0, 0xa8)) + 0x8000) & 0xffff));
            }
            M(s32, a0, 0x48) = vC;
            M(s32, a0, 0x74) = v10;
            M(s32, a0, 0x54)++;
            L734:;
            break;
        case 5:
            if (M(f32, a0, 0x38) == M(f32, a0, 0x40)) {
                func_0011E418(a0);
            }
            break;
        }
        break;
    }
}
